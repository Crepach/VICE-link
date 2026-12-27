#pragma once
// Included inside quick. Only script ticks issue natives, including cleanup.
// A command gets a short renewable lease while the same Flipper remains connected.
bool freshRequest(DWORD now) noexcept {
    uint64_t lease=uint64_t(InterlockedCompareExchange64(menu.box+5,0,0));
    return DWORD(lease>>32)==menu.request && DWORD(now-DWORD(lease))<950;
}
bool flag(Operation op,bool expected=true) noexcept {
    NativeCall call;
    return invoke(op,call) && call.ctx.return_count && call.return_bool()==expected;
}
bool modelReady(Operation op,uint64_t model) noexcept {
    NativeCall call;
    call.push_u64(model);
    return invoke(op,call) && call.ctx.return_count && call.return_bool();
}
bool finitePosition(vise::Vec3 p) noexcept {
    return std::abs(p.x)<100000.f && std::abs(p.y)<100000.f && std::abs(p.z)<5000.f;
}
bool readPin(vise::Vec3& p) noexcept {
    if(!flag(PinActive)) return false;
    NativeCall call;
    if(!invoke(PinCoords,call) || call.ctx.return_count<2) return false;
    p=call.return_vec3();
    return finitePosition(p) && (p.x!=0.f || p.y!=0.f);
}
void cleanup() noexcept {
    if(menu.scene) {
        NativeCall stop;
        invoke(StopScene,stop);
        menu.scene=false;
    }
    if(menu.focus) {
        NativeCall clear;
        invoke(ClearFocus,clear);
        menu.focus=false;
    }
    if(menu.requestedModel) {
        NativeCall drop;
        drop.push_u64(menu.requestedModel);
        invoke(ReleaseModel,drop);
        menu.requestedModel=0;
    }
    menu.moved=false;
}
bool requestCollision(vise::Vec3 pos) noexcept {
    NativeCall load;
    load.push_vec3(pos);
    return invoke(Collision,load);
}
bool surface(vise::Vec3& p,float ceiling) noexcept {
    // The game writes aligned SIMD outputs for ground and water.
    alignas(16) float normal[4]{},z[4]{},water[4]{};
    NativeCall probe;
    probe.push_vec3({p.x,p.y,ceiling});
    probe.push_u64(reinterpret_cast<uintptr_t>(z));
    probe.push_u64(reinterpret_cast<uintptr_t>(normal));
    if(!invoke(Ground,probe) || !probe.ctx.return_count || !probe.return_bool() ||
       !std::isfinite(z[0]) || z[0]<-150.f || z[0]>ceiling || !(normal[2]>.65f)) return false;
    NativeCall wet;
    wet.push_vec3({p.x,p.y,std::max(z[0],0.f)+40.f});
    wet.push_u64(reinterpret_cast<uintptr_t>(water));
    if(!invoke(Water,wet) || !wet.ctx.return_count ||
       (wet.return_bool() && (!std::isfinite(water[0]) || water[0]>z[0]+.25f))) return false;
    p.z=z[0]+1.f;
    return true;
}
// Focus only while this request owns the scene. Never stop another script's scene.
void focusAt(vise::Vec3 p) noexcept {
    if(!menu.ids[SetFocus] || !menu.ids[ClearFocus]) return;
    NativeCall call;
    call.push_vec3(p);
    call.push_vec3({});
    if(invoke(SetFocus,call)) menu.focus=true;
}
unsigned beginTravel(unsigned id) noexcept {
    if(id==Waypoint) {
        if(!menu.hasPin) return LostPin;
        menu.band=0;
        if(!flag(SceneActive,false)) return 0;
        vise::Vec3 focus{menu.pin.x,menu.pin.y,40.f};
        if(!requestCollision(focus)) return Blocked;
        NativeCall scene;
        scene.push_vec3(focus);
        scene.push_f32(65.f);
        scene.push_i32(0);
        menu.scene=invoke(StartScene,scene) && scene.ctx.return_count && scene.return_bool();
        if(menu.scene) focusAt(focus);
    } else {
        if(!menu.model) return Blocked;
        NativeCall load;
        load.push_u64(menu.model);
        if(!invoke(RequestModel,load)) return Blocked;
        menu.requestedModel=menu.model;
    }
    return 0;
}
unsigned advanceTravel(DWORD now) noexcept {
    NativeHandle anchor=menu.vehicle.valid()?menu.vehicle:menu.player;
    if(!exists(anchor)) return menu.moved?Unknown:Blocked;
    auto coords=read(Coords,anchor);
    auto pos=coords.return_vec3();
    if(coords.ctx.return_count<2 || !finitePosition(pos)) return menu.moved?Unknown:Blocked;
    if(menu.moved) {
        const auto d=menu.destination;
        if(std::hypot(d.x-pos.x,d.y-pos.y,d.z-pos.z)<5.f) {
            session.host.log(VISE_LOG_INFO,"[ViceLink] Waypoint arrival verified");
            return Verified;
        }
        return now-menu.since>1000?Unknown:0u;
    }
    if(now-menu.since>7000) {
        if(menu.pending!=Waypoint) return Blocked;
        session.host.log(VISE_LOG_WARN,"[ViceLink] No safe ground at waypoint after 7 seconds");
        return UnsafeGround;
    }
    if(menu.pending==Waypoint) {
        auto pin=menu.pin;
        if(!requestCollision({pin.x,pin.y,30.f})) return Blocked;
        // A scene readiness flag can stay false even when local collision is available.
        // The ground, slope and water tests below are mandatory on every path.
        const DWORD elapsed=now-menu.since;
        if(menu.scene && !flag(SceneReady) && elapsed<1000) return 0;
        if(!surface(pin,1000.f)) {
            unsigned band=elapsed/1300;
            if(menu.scene && band!=menu.band) {
                menu.band=band;
                constexpr float heights[]={40.f,8.f,140.f};
                focusAt({pin.x,pin.y,heights[band%3]});
            }
            return 0;
        }
        NativeCall move;
        move.push_handle(anchor);
        move.push_vec3(pin);
        move.push_bool(false); move.push_bool(false); move.push_bool(false); move.push_f32(0.f);
        if(!invoke(Position,move)) return Unknown;
        menu.destination=pin;
        menu.moved=true;
        menu.since=now;
        return 0;
    }
    if(!modelReady(LoadedModel,menu.requestedModel)) return 0;
    NativeCall heading;
    heading.push_handle(anchor);
    if(!invoke(Heading,heading) || !heading.ctx.return_count || !std::isfinite(heading.return_f32())) return Blocked;
    float angle=heading.return_f32();
    vise::Vec3 spawnPos{pos.x+6.f*std::cos(angle),pos.y+6.f*std::sin(angle),pos.z};
    if(!requestCollision(spawnPos) || !surface(spawnPos,pos.z+4.f) || std::abs(spawnPos.z-pos.z)>4.f) return Blocked;
    NativeCall create;
    create.push_u64(menu.requestedModel);
    create.push_vec3(spawnPos);
    create.push_f32(angle);
    if(!invoke(CreateCar,create) || !create.ctx.return_count) return Unknown;
    // The runtime reports queue acceptance, not the spawned entity.
    return create.return_i32()==1?Sent:Blocked;
}
