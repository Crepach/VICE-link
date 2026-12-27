#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <vise.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <string_view>

// VISE owns the script thread. No serial I/O, file writes or waits in on_tick.
namespace {
using namespace std::literals;
using vise::NativeCall;
using vise::NativeHandle;
enum Read { Ped, Exists, Character, Health, MaxHealth, Wanted, Vehicle, Speed, Engine,
            Bond, Tier, PartnerActive, PartnerHash, PartnerPed, SameGroup, Coords,
            Phone, Low, Medium, High, Locked, SetBond, Count };
constexpr std::array<std::string_view, Count> names{
    "PLAYER::PLAYER_PED_ID", "ENTITY::DOES_ENTITY_EXIST", "PLAYER::_GET_PLAYER_CHARACTER_HASH",
    "ENTITY::GET_ENTITY_HEALTH", "ENTITY::GET_ENTITY_MAX_HEALTH", "PLAYER::GET_PLAYER_WANTED_LEVEL",
    "PED::GET_VEHICLE_PED_IS_USING", "ENTITY::GET_ENTITY_SPEED", "VEHICLE::GET_VEHICLE_ENGINE_HEALTH",
    "PLAYER::_GET_RELATIONSHIP_VALUE", "PLAYER::_GET_RELATIONSHIP_TIER",
    "PLAYER::_IS_SWITCH_PARTNER_ACTIVE", "PLAYER::_GET_PARTNER_PLAYER_CHARACTER_HASH",
    "PLAYER::_GET_PARTNER_PED", "PED::_ARE_BOTH_PEDS_IN_SAME_BUDDY_GROUP",
    "ENTITY::GET_ENTITY_COORDS", "MOBILE::_IS_PED_MOBILE_PHONE_ACTIVE",
    "PLAYER::_IS_STORY_CHARACTER_TEMPERAMENT_LOW", "PLAYER::_IS_STORY_CHARACTER_TEMPERAMENT_MEDIUM",
    "PLAYER::_IS_STORY_CHARACTER_TEMPERAMENT_HIGH",
    "PLAYER::_IS_PROTAGONIST_RELATIONSHIP_LEVEL_LOCKED", "PLAYER::_SET_RELATIONSHIP_VALUE"
};
struct Session {
    vise::Host host;
    vise_handle_t tick{};
    std::array<uint64_t, Count> ids{};
    HANDLE mapping{};
    LONG64* snapshot{};
    HANDLE control{};
    LONG64* box{};
    uint64_t awaiting{};
    DWORD generation{}, active{};
    NativeHandle actor{};
    unsigned hero{};
    DWORD since{};
    DWORD last{};
    bool started{};
};
Session session;

NativeCall read(Read which, NativeHandle entity = {}, NativeHandle other = {}, uint32_t hash = 0) noexcept {
    NativeCall call;
    if(entity.valid()) call.push_handle(entity);
    if(other.valid()) call.push_handle(other);
    if(which == Vehicle || which == Character || which == Coords) call.push_u64(0);
    if(which == Low || which == Medium || which == High) call.push_u64(hash);
    if(!session.ids[which] || session.host.invoke_native(session.ids[which], call) != VISE_OK)
        call.reset();
    return call;
}

bool exists(NativeHandle h) noexcept {
    return h.valid() && read(Exists, h).return_bool();
}

constexpr unsigned character_id(uint32_t hash) {
    return hash == 0x072B3FF4u ? 1 : hash == 0xD058819Fu ? 2 : 0;
}

// Temperament keys are the story names, not the player_* character IDs.
constexpr uint32_t story_key(std::string_view text) {
    uint32_t h = 0;
    for(char c : text) {
        h += uint8_t(c);
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    return h + (h << 15);
}
static_assert(story_key("player_jason") == 0x072B3FF4u);
static_assert(story_key("player_lucia") == 0xD058819Fu);

uint32_t social(NativeHandle player, unsigned hero) noexcept {
    unsigned bond = 127, tier = 0, mood = 0, group = 0, metres = 65535;
    const auto partner = character_id(read(PartnerHash).return_u32());
    const auto phone = read(Phone, player).return_bool();
    if(hero && (!partner || partner != hero)) {
        const auto value = read(Bond);
        const float v = value.return_f32();
        if(value.ctx.return_count && v >= 0 && v <= 100) bond = unsigned(std::lround(v));
        const auto level = read(Tier);
        if(level.ctx.return_count && level.return_u32() <= 2) tier = level.return_u32() + 1;
        const uint32_t key = hero == 1 ? story_key("lucia") : story_key("jason");
        unsigned hits = 0;
        for(auto category : {Low, Medium, High}) {
            if(read(category, {}, {}, key).return_bool()) {
                ++hits;
                mood = 1 + unsigned(category - Low);
            }
        }
        if(hits != 1) mood = 0;
        if(read(PartnerActive).return_bool()) {
            const auto ped = read(PartnerPed).return_handle();
            if(ped != player && exists(ped)) {
                const auto same = read(SameGroup, player, ped);
                if(same.ctx.return_count) group = same.return_bool() ? 2 : 1;
                const auto from = read(Coords, player);
                const auto to = read(Coords, ped);
                if(from.ctx.return_count >= 2 && to.ctx.return_count >= 2) {
                    const auto a = from.return_vec3(), b = to.return_vec3();
                    const double distance = std::hypot(a.x - b.x, a.y - b.y, a.z - b.z);
                    if(distance < 65534.) metres = unsigned(std::lround(distance));
                }
            }
        }
    }
    return bond | (tier << 7) | (mood << 9) | (group << 11) | (unsigned(phone) << 13) |
           ((partner == hero ? 0u : partner) << 14) | (metres << 16);
}

// Only named VISE functions used by the single-player trainer. Each action is one-shot.
namespace quick {
enum Action : unsigned { Heal=1, Armour, ClearWanted, Repair, Refuel, ShieldOn,
    ShieldOff, Noon, Midnight, ClearSky, Rain, Sunrise, Waypoint, FavoriteCar };
enum Status : unsigned { Verified=1, Sent, Blocked, Unknown, NoArmour, UnsafeGround, LostPin };
enum Operation { SetHealth, MaxArmour, SetArmour, TotalArmour, Clear, Fix, Tyre, Motor, Body,
    Tank, Fuel, Shield, SetTime, Hour, Weather, PinActive, PinCoords, Ground, Water, Collision,
    SceneActive, StartScene, SceneReady, StopScene, Position, Heading, ValidModel, IsVehicle,
    RequestModel, LoadedModel, ReleaseModel, CreateCar, SetFocus, ClearFocus, Size };
constexpr std::array<std::string_view, Size> functions{
    "ENTITY::SET_ENTITY_HEALTH", "PED::_GET_PED_MAX_ARMOUR_ON_BODY_PART",
    "PED::_FORCE_SET_PED_ARMOUR_ON_BODY_PART", "PED::_GET_PED_TOTAL_ARMOUR",
    "PLAYER::CLEAR_PLAYER_WANTED_LEVEL", "VEHICLE::SET_VEHICLE_FIXED",
    "VEHICLE::SET_VEHICLE_TYRE_FIXED", "VEHICLE::SET_VEHICLE_ENGINE_HEALTH",
    "VEHICLE::SET_VEHICLE_BODY_HEALTH", "VEHICLE::SET_VEHICLE_PETROL_TANK_HEALTH",
    "VEHICLE::_SET_PETROL_LEVEL_FRACTION", "ENTITY::SET_ENTITY_INVINCIBLE",
    "CLOCK::SET_CLOCK_TIME", "CLOCK::GET_CLOCK_HOURS", "MISC::SET_CURR_WEATHER_STATE",
    "MAP::IS_WAYPOINT_ACTIVE","MAP::_GET_WAYPOINT_COORDS","MISC::GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD",
    "WATER::GET_WATER_HEIGHT_NO_WAVES","STREAMING::REQUEST_COLLISION_AT_COORD",
    "STREAMING::IS_LOAD_SCENE_ACTIVE","STREAMING::LOAD_SCENE_START_SPHERE",
    "STREAMING::IS_LOAD_SCENE_LOADED","STREAMING::LOAD_SCENE_STOP","ENTITY::SET_ENTITY_COORDS_NO_OFFSET",
    "ENTITY::GET_ENTITY_HEADING","STREAMING::IS_MODEL_VALID","STREAMING::IS_MODEL_A_VEHICLE",
    "STREAMING::REQUEST_MODEL","STREAMING::HAS_MODEL_LOADED","STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED",
    "VISE::_CREATE_VEHICLE","STREAMING::SET_FOCUS_POS_AND_VEL","STREAMING::CLEAR_FOCUS"
};
struct Channel {
    HANDLE mapping{};
    LONG64* box{};
    std::array<uint64_t,Size> ids{};
    NativeHandle player{}, vehicle{};
    unsigned hero{}, context{}, pending{};
    DWORD request{}, since{};
    uint32_t mask{},generation{};
    uint64_t model{},requestedModel{};
    vise::Vec3 pin{},destination{};
    bool hasPin{},scene{},moved{},focus{};
    float armourBefore{},lastTotal{};
    unsigned band{};
};
Channel menu;

void open() noexcept {
    auto& ids=menu.ids;
    for(size_t i=0;i<Size;++i)
        if(session.host.resolve_native_name(functions[i],&ids[i])!=VISE_OK) ids[i]=0;
    auto enable=[](unsigned id,bool available) {
        if(available) menu.mask |= 1u << (id-1);
    };
    enable(Heal,ids[SetHealth]!=0);
    enable(Armour,ids[MaxArmour] && ids[SetArmour] && ids[TotalArmour]);
    enable(ClearWanted,ids[Clear]!=0);
    enable(Repair,ids[Fix] && ids[Tyre] && ids[Motor] && ids[Body] && ids[Tank]);
    enable(Refuel,ids[Fuel]!=0);
    for(unsigned id:{ShieldOn,ShieldOff}) enable(id,ids[Shield]!=0);
    for(unsigned id:{Noon,Midnight,Sunrise}) enable(id,ids[SetTime]!=0);
    for(unsigned id:{ClearSky,Rain}) enable(id,ids[Weather]!=0);
    bool terrain=ids[Ground] && ids[Water] && ids[Collision];
    enable(Waypoint,terrain && ids[PinActive] && ids[PinCoords] && ids[SceneActive] && ids[StartScene] &&
        ids[SceneReady] && ids[StopScene] && ids[Position]);
    enable(FavoriteCar,terrain && ids[Heading] && ids[ValidModel] && ids[IsVehicle] && ids[RequestModel] &&
        ids[LoadedModel] && ids[ReleaseModel] && ids[CreateCar]);
    menu.mapping=CreateFileMappingW(INVALID_HANDLE_VALUE,nullptr,PAGE_READWRITE,0,48,L"Local\\ViceLink.Menu.2");
    if(menu.mapping) menu.box=static_cast<LONG64*>(MapViewOfFile(menu.mapping,FILE_MAP_WRITE,0,0,48));
    if(menu.box) {
        for(int i=1;i<6;i++) InterlockedExchange64(menu.box+i,0);
        InterlockedExchange64(menu.box,GetCurrentProcessId());
    }
}
void cleanup() noexcept;
void close() noexcept {
    cleanup();
    if(menu.box) {
        InterlockedExchange64(menu.box,0);
        UnmapViewOfFile(menu.box);
    }
    if(menu.mapping) CloseHandle(menu.mapping);
    menu=Channel{};
}
bool invoke(Operation op,NativeCall& call) noexcept {
    return menu.ids[op] && session.host.invoke_native(menu.ids[op],call)==VISE_OK;
}
#include "Travel.h"
unsigned hour(unsigned id) noexcept {
    return id==Noon?12u:id==Sunrise?6u:0u;
}
float armourTotal() noexcept {
    NativeCall call;
    call.push_handle(menu.player);
    if(!invoke(TotalArmour,call) || !call.ctx.return_count) return -1.f;
    float total=call.return_f32();
    return std::isfinite(total) && total>=0 ? total : -1.f;
}
unsigned apply(unsigned id) noexcept {
    NativeCall call;
    auto ped=menu.player, veh=menu.vehicle;
    if(id==Waypoint || id==FavoriteCar) return beginTravel(id);
    if(id==Heal) {
        const auto limit=read(MaxHealth,ped);
        if(!limit.ctx.return_count || limit.return_i32()<=0) return Blocked;
        call.push_handle(ped);
        call.push_i32(limit.return_i32());
        call.push_handle({});
        call.push_bool(false);
        call.push_bool(false);
        return invoke(SetHealth,call)?0u:Unknown;
    }
    if(id==Armour) {
        menu.armourBefore=menu.lastTotal=armourTotal();
        if(menu.armourBefore<0) return Unknown;
        std::array<float,6> zones{};
        bool equipped=false;
        for(int i=0;i<6;++i) {
            NativeCall cap;
            cap.push_handle(ped);
            cap.push_i32(i);
            if(!invoke(MaxArmour,cap) || !cap.ctx.return_count || !std::isfinite(cap.return_f32()))
                return Blocked;
            zones[i]=cap.return_f32();
            if(zones[i]>0) equipped=true;
        }
        // A missing vest reports -1 on every part. Never synthesize a capacity.
        if(!equipped) return NoArmour;
        for(int i=0;i<6;++i) {
            if(zones[i]<=0) continue;
            NativeCall set;
            set.push_handle(ped);
            set.push_f32(zones[i]);
            set.push_i32(i);
            set.push_bool(false);
            if(!invoke(SetArmour,set)) return Unknown;
        }
        return 0;
    }
    if(id==ClearWanted) {
        call.push_handle(ped);
        return invoke(Clear,call)?0u:Unknown;
    }
    if(id==Repair || id==Refuel) {
        if(!exists(veh)) return Blocked;
        call.push_handle(veh);
        if(id==Refuel) {
            call.push_f32(1.f);
            return invoke(Fuel,call)?Sent:Unknown;
        }
        if(!invoke(Fix,call)) return Unknown;
        for(int i=0;i<8;i++) {
            NativeCall tyre;
            tyre.push_handle(veh);
            tyre.push_i32(i);
            if(!invoke(Tyre,tyre)) return Unknown;
        }
        for(auto op:{Motor,Body,Tank}) {
            NativeCall repair;
            repair.push_handle(veh);
            repair.push_f32(1.f);
            if(!invoke(op,repair)) return Unknown;
        }
        return 0;
    }
    if(id==ShieldOn || id==ShieldOff) {
        call.push_handle(ped);
        call.push_bool(id==ShieldOn);
        return invoke(Shield,call)?Sent:Unknown;
    }
    if(id==Noon || id==Midnight || id==Sunrise) {
        call.push_u32(hour(id)); call.push_i32(0); call.push_i32(0); call.push_bool(true);
        if(!invoke(SetTime,call)) return Unknown;
        return menu.ids[Hour]?0u:Sent;
    }
    if(id==ClearSky || id==Rain) {
        uint32_t sky=story_key(id==ClearSky?"clear":"rain");
        call.push_u32(sky); call.push_u32(sky); call.push_f32(0.f); call.push_bool(true);
        return invoke(Weather,call)?Sent:Unknown;
    }
    return Blocked;
}
bool observed(unsigned id,uint32_t player) noexcept {
    if(id==Heal) return ((player>>2)&127)==100;
    if(id==ClearWanted) return ((player>>9)&7)==0;
    if(id==Repair) return ((player>>23)&127)==100;
    NativeCall clock;
    return invoke(Hour,clock) && clock.ctx.return_count && clock.return_u32()==hour(id);
}
void reply(unsigned result) noexcept {
    if(menu.pending==Armour) {
        char msg[110]{};
        std::snprintf(msg,sizeof(msg),"[ViceLink] armour before %.2f after %.2f result %u",
            menu.armourBefore,menu.lastTotal,result);
        session.host.log(VISE_LOG_INFO,msg);
    }
    cleanup();
    InterlockedExchange64(menu.box+2,LONG64((uint64_t(menu.request)<<32)|result));
    menu.pending=0;
}
void service(DWORD now,uint32_t player,NativeHandle ped,NativeHandle veh) noexcept {
    if(!menu.box) return;
    unsigned hero=player&3;
    unsigned hp=(player>>2)&127;
    bool live=session.active && hero && ped.valid() && !(player>>31) && hp>0 && hp<=100;
    vise::Vec3 pin{};
    const bool settled=live && menu.generation==session.active && menu.player==ped;
    bool hasPin=settled && readPin(pin);
    // The map clears the waypoint on arrival. Keep the request context stable
    // until the next position sample confirms the move.
    if(!hasPin && settled && menu.pending==Waypoint && menu.moved) {
        hasPin=menu.hasPin;
        pin=menu.pin;
    }
    uint64_t model=uint64_t(InterlockedCompareExchange64(menu.box+4,0,0));
    const bool changed=menu.hero!=hero || menu.vehicle!=veh || menu.player!=ped ||
        menu.generation!=session.active || hasPin!=menu.hasPin || menu.model!=model ||
        (hasPin && std::hypot(pin.x-menu.pin.x,pin.y-menu.pin.y)>0.25f);
    const bool sameAnchor=menu.generation==session.active && menu.player==ped && menu.vehicle==veh;
    if(changed) {
        menu.context=menu.context%65535+1;
        menu.hero=hero;
        menu.generation=session.active;
        menu.hasPin=hasPin;
        menu.pin=pin;
        menu.model=model;
        menu.player=ped;
        menu.vehicle=veh;
    }
    uint32_t mask=live?menu.mask:0;
    if(!hasPin) mask &= ~(1u<<(Waypoint-1));
    if(!settled || !model || !modelReady(ValidModel,model) || !modelReady(IsVehicle,model)) mask &= ~(1u<<(FavoriteCar-1));
    if(!veh.valid()) mask &= ~((1u<<(Repair-1))|(1u<<(Refuel-1)));
    InterlockedExchange64(menu.box+3,LONG64((uint64_t(now)<<32)|(menu.context<<16)|mask));
    if(menu.pending) {
        if(menu.pending>=Waypoint) {
            // Arrival may clear the marker. Verify the same entity after moving.
            unsigned result=(!live || !freshRequest(now))?(menu.moved?Unknown:Blocked):
                menu.moved ? (sameAnchor?advanceTravel(now):Unknown) :
                changed ? (menu.pending==Waypoint && !hasPin?LostPin:Blocked) : advanceTravel(now);
            if(result) reply(result);
        } else if(changed || !live) reply(Unknown);
        else if(menu.pending==Armour) {
            menu.lastTotal=armourTotal();
            const DWORD elapsed=now-menu.since;
            if(elapsed>=200 && menu.lastTotal>menu.armourBefore) reply(Verified);
            else if(elapsed>=750) reply(menu.lastTotal==0.f?NoArmour:Unknown);
        }
        else if(observed(menu.pending,player)) reply(Verified);
        else if(DWORD(now-menu.since)>750) reply(Unknown);
        return;
    }
    auto cmd=uint64_t(InterlockedExchange64(menu.box+1,0));
    if(!cmd) return;
    DWORD issued=DWORD(cmd>>32);
    if(!issued || (menu.request && LONG(issued-menu.request)<=0)) return;
    if(DWORD(now-issued)>750) return;
    menu.request=issued;
    unsigned id=unsigned(cmd&255u);
    if(!live || (cmd&0xff00u)!=(0xa000u|(hero<<8)) || ((cmd>>16)&65535)!=menu.context ||
       id<Heal || id>FavoriteCar || (id>=Waypoint && !freshRequest(now)) || !(mask&(1u<<(id-1)))) {
        reply(Blocked);
        return;
    }
    unsigned result=apply(id);
    if(result) reply(result);
    else { menu.pending=id; menu.since=now; }
}
}

uint32_t sample(uint32_t& companion, NativeHandle& actor, NativeHandle& vehicle) noexcept {
    const auto ped = read(Ped).return_handle();
    if(!exists(ped)) return 0;
    const auto who = read(Character).return_u32();
    const unsigned hero = character_id(who);
    companion = social(ped, hero);
    const auto hp = read(Health, ped);
    const auto total = read(MaxHealth, ped).return_i32();
    unsigned percent = 127;
    if(hp.ctx.return_count && total > 0 && hp.return_i32() >= 0)
        percent = unsigned(std::lround(std::min(100., 100. * hp.return_i32() / total)));
    const auto alert = read(Wanted, ped);
    const unsigned stars = alert.ctx.return_count && alert.return_u32() <= 6 ? alert.return_u32() : 7;
    const auto car = read(Vehicle, ped).return_handle();
    const bool driving = exists(car);
    actor=ped;
    if(driving) vehicle=car;
    unsigned engine = 127, speed = 1023;
    if(driving) {
        const auto state = read(Engine, car);
        const float f = state.return_f32();
        if(state.ctx.return_count && f >= 0 && f <= 1.01f)
            engine = unsigned(std::lround(std::min(f, 1.f) * 100));
    }
    const auto velocity = read(Speed, driving ? car : ped);
    const float mps = velocity.return_f32();
    if(velocity.ctx.return_count && mps >= 0 && mps <= 284)
        speed = unsigned(std::lround(mps * 3.6));
    int32_t menu = 0;
    const bool overlay = session.host.is_menu_open(&menu) == VISE_OK && menu != 0;
    return hero | (percent << 2) | (stars << 9) | (unsigned(driving) << 12) |
           (speed << 13) | (engine << 23) | (1u << 30) | (unsigned(overlay) << 31);
}

// Only explicit, short-lived, compare-before-set requests. No writes to story bounds.
// box[0] = process, box[1] = request, box[2] = result tagged with request tick.
void service_bond(DWORD now, uint32_t player, uint32_t companion) noexcept {
    auto* box = session.box;
    if(!box) return;
    const unsigned hero = player & 3, observed = companion & 127;
    const bool ready = session.active && ((player>>2)&127)>0 && ((player>>2)&127)<=100 && hero && (player & (1u << 30)) && !(player >> 31) && observed <= 100 &&
                       ((companion >> 14) & 3) == 3 - hero;
    if(session.awaiting) {
        const auto cmd = session.awaiting;
        const bool same = ready && (cmd & 3) == hero && session.active == DWORD(InterlockedCompareExchange64(box+3,0,0));
        const bool verified = same && observed == ((cmd >> 9) & 127);
        if(verified || !same || DWORD(now - session.since) >= 1600) {
            InterlockedExchange64(box + 2, LONG64((cmd & 0xffffffff00000000ULL) | (verified ? 1 : 3)));
            session.awaiting = 0;
        }
        return;
    }
    const auto cmd = uint64_t(InterlockedExchange64(box + 1, 0));
    if(!cmd) return;
    const uint64_t stamp = cmd & 0xffffffff00000000ULL;
    if((uint64_t(InterlockedCompareExchange64(box+2,0,0)) >> 32) == (cmd >> 32)) return;
    const auto target = unsigned((cmd >> 9) & 127);
    bool allowed = ready && session.active == DWORD(InterlockedCompareExchange64(box+3,0,0)) && (cmd & 3) == hero && ((cmd >> 2) & 127) == observed &&
        target <= 100 && target != observed && ((cmd >> 16) & 65535) == 0x564c &&
        DWORD(now - DWORD(cmd >> 32)) < 1000 && session.ids[Locked] && session.ids[SetBond];
    if(allowed) {
        auto locked = read(Locked);
        allowed = locked.ctx.return_count && !locked.return_bool();
    }
    if(!allowed) {
        InterlockedExchange64(box + 2, LONG64(stamp | 2));
        return;
    }
    NativeCall call;
    call.push_u64(target);
    call.push_u64(0);
    // Even an ambiguous native failure must be reconciled, never automatically retried.
    session.host.invoke_native(session.ids[SetBond], call);
    session.awaiting = cmd;
    session.since = now;
}

void VISE_CALL on_tick(void*, double) noexcept {
    const DWORD now = GetTickCount();
    if(session.started && DWORD(now - session.last) < 100) return;
    const bool continuity=session.started && DWORD(now-session.last)<1500;
    session.started = true;
    session.last = now;
    uint32_t companion = 0;
    const uint64_t stamp = uint64_t(now) << 32;
    NativeHandle actor{},vehicle{};
    const uint32_t player = sample(companion,actor,vehicle);
    // Infer continuity from existing telemetry only. The save system's internal
    // load/restore calls are unsafe to poll, and VISE exposes no reliable slot ID.
    const unsigned hero=player&3u, hp=(player>>2)&127u;
    const bool stable=actor.valid() && hero && hp>0 && hp<=100;
    if(!stable) session.active=0;
    else if(!session.active || !continuity || actor!=session.actor || hero!=session.hero) {
        if(!++session.generation) ++session.generation;
        session.active=session.generation;
    }
    session.actor=actor;
    session.hero=hero;
    InterlockedExchange64(session.snapshot+2,LONG64((uint64_t(session.active)<<32)|GetCurrentProcessId()));
    quick::service(now,player,actor,vehicle);
    service_bond(now, player, companion);
    InterlockedExchange64(session.snapshot + 1, static_cast<LONG64>(stamp | companion));
    InterlockedExchange64(session.snapshot, static_cast<LONG64>(stamp | player));
}

void release() noexcept {
    quick::close();
    if(session.snapshot) {
        InterlockedExchange64(session.snapshot, 0);
        InterlockedExchange64(session.snapshot + 1, 0);
        InterlockedExchange64(session.snapshot + 2, 0);
        UnmapViewOfFile(session.snapshot);
    }
    if(session.box) {
        InterlockedExchange64(session.box, 0);
        UnmapViewOfFile(session.box);
    }
    if(session.control) CloseHandle(session.control);
    if(session.mapping) CloseHandle(session.mapping);
    session = Session{};
}
}

VISE_PLUGIN_ENTRY(const vise_host_api_v1* host, vise_plugin_info_v1* info) {
    if(!host || !info || !vise_host_compatible(host)) return VISE_ERR_ABI_MISMATCH;
    if(session.mapping) return VISE_ERR_ALREADY_REGISTERED;
    vise::Host api(host);
    vise_target_image_info_v1 target{};
    target.size = sizeof(target);
    if(!api.has_capability("script_tick") || !api.has_natives() ||
       api.target_image(&target) != VISE_OK || !target.build.data ||
       std::string_view(target.build.data, target.build.len) != "1.0.2.1"sv)
        return VISE_ERR_NOT_SUPPORTED;

    vise::fill_info(info, "ViceLink", "1.0.0", "Vice Link");
    session.host = api;
    session.generation=GetTickCount();
    for(size_t i = 0; i < Count; ++i) {
        if(api.resolve_native_name(names[i], &session.ids[i]) != VISE_OK) {
            if(i >= Bond) {
                session.ids[i] = 0;
                api.log(VISE_LOG_WARN, names[i]);
                continue;
            }
            api.log(VISE_LOG_ERROR, names[i]);
            release();
            return VISE_ERR_NOT_FOUND;
        }
    }
    session.mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE,
                                         0, 24, L"Local\\ViceLink.Telemetry.2");
    if(session.mapping)
        session.snapshot = static_cast<LONG64*>(MapViewOfFile(session.mapping, FILE_MAP_WRITE, 0, 0, 24));
    if(!session.snapshot) { release(); return VISE_ERR_UNAVAILABLE; }
    InterlockedExchange64(session.snapshot + 2, GetCurrentProcessId());
    if(session.ids[SetBond] && session.ids[Locked]) {
        session.control = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE,
                                            0, 32, L"Local\\ViceLink.Bond.2");
        if(session.control)
            session.box = static_cast<LONG64*>(MapViewOfFile(session.control, FILE_MAP_WRITE, 0, 0, 32));
        if(session.box) {
            InterlockedExchange64(session.box + 1, 0);
            InterlockedExchange64(session.box + 2, 0);
            InterlockedExchange64(session.box, GetCurrentProcessId());
        }
    }
    quick::open();
    const auto result = api.register_tick(on_tick, nullptr, &session.tick);
    if(result != VISE_OK) { release(); return result; }
    api.log(VISE_LOG_INFO, "[ViceLink] 1.0.0 telemetry ready");
    return VISE_OK;
}

VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1* host) {
    if(!session.mapping || host != session.host.get()) return;
    if(vise_handle_valid(session.tick)) session.host.unregister_tick(session.tick);
    release();
}
