#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <vise.h>
#include <bit>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <string_view>

// A tiny VISE host exercising the actual .asi and its interprocess hand-off.
static vise_tick_fn tick;
static void* cookie;
static bool playing = true;
static unsigned id;
static bool fail_speed = false, locked = false;
static unsigned value = 76, writes = 0;
static bool hasVest=true;
static unsigned hp=150,stars=3,hour=9,events=0,armour=0,tyres=0;
static float engine=.83f;
static bool pin=false,scene=false,submerged=false;
static uint64_t actorGeneration=222;
static unsigned releases=0;
static uint64_t location=0,altitude=0;
static constexpr uint64_t vehicleModel=0xcbd8a7b341bd9b02ULL; // MurmurHash3 x64_128("hello").lo
static const char* build = "1.0.2.1";
static const char* const getters[] = {
    "PLAYER::PLAYER_PED_ID", "ENTITY::DOES_ENTITY_EXIST", "PLAYER::_GET_PLAYER_CHARACTER_HASH",
    "ENTITY::GET_ENTITY_HEALTH", "ENTITY::GET_ENTITY_MAX_HEALTH", "PLAYER::GET_PLAYER_WANTED_LEVEL",
    "PED::GET_VEHICLE_PED_IS_USING", "ENTITY::GET_ENTITY_SPEED", "VEHICLE::GET_VEHICLE_ENGINE_HEALTH",
    "PLAYER::_GET_RELATIONSHIP_VALUE", "PLAYER::_GET_RELATIONSHIP_TIER",
    "PLAYER::_IS_SWITCH_PARTNER_ACTIVE", "PLAYER::_GET_PARTNER_PLAYER_CHARACTER_HASH",
    "PLAYER::_GET_PARTNER_PED", "PED::_ARE_BOTH_PEDS_IN_SAME_BUDDY_GROUP",
    "ENTITY::GET_ENTITY_COORDS", "MOBILE::_IS_PED_MOBILE_PHONE_ACTIVE",
    "PLAYER::_IS_STORY_CHARACTER_TEMPERAMENT_LOW", "PLAYER::_IS_STORY_CHARACTER_TEMPERAMENT_MEDIUM",
    "PLAYER::_IS_STORY_CHARACTER_TEMPERAMENT_HIGH",
    "PLAYER::_IS_PROTAGONIST_RELATIONSHIP_LEVEL_LOCKED", "PLAYER::_SET_RELATIONSHIP_VALUE",
    "ENTITY::SET_ENTITY_HEALTH", "PED::_GET_PED_MAX_ARMOUR_ON_BODY_PART",
    "PED::_FORCE_SET_PED_ARMOUR_ON_BODY_PART", "PED::_GET_PED_TOTAL_ARMOUR",
    "PLAYER::CLEAR_PLAYER_WANTED_LEVEL", "VEHICLE::SET_VEHICLE_FIXED",
    "VEHICLE::SET_VEHICLE_TYRE_FIXED", "VEHICLE::SET_VEHICLE_ENGINE_HEALTH",
    "VEHICLE::SET_VEHICLE_BODY_HEALTH", "VEHICLE::SET_VEHICLE_PETROL_TANK_HEALTH",
    "VEHICLE::_SET_PETROL_LEVEL_FRACTION", "ENTITY::SET_ENTITY_INVINCIBLE",
    "CLOCK::SET_CLOCK_TIME", "CLOCK::GET_CLOCK_HOURS", "MISC::SET_CURR_WEATHER_STATE",
    nullptr,nullptr, // Keep the remaining mock IDs stable.
    "MAP::IS_WAYPOINT_ACTIVE","MAP::_GET_WAYPOINT_COORDS","MISC::GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD",
    "WATER::GET_WATER_HEIGHT_NO_WAVES","STREAMING::REQUEST_COLLISION_AT_COORD",
    "STREAMING::IS_LOAD_SCENE_ACTIVE","STREAMING::LOAD_SCENE_START_SPHERE",
    "STREAMING::IS_LOAD_SCENE_LOADED","STREAMING::LOAD_SCENE_STOP","ENTITY::SET_ENTITY_COORDS_NO_OFFSET",
    "ENTITY::GET_ENTITY_HEADING","STREAMING::IS_MODEL_VALID","STREAMING::IS_MODEL_A_VEHICLE",
    "STREAMING::REQUEST_MODEL","STREAMING::HAS_MODEL_LOADED","STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED",
    "VISE::_CREATE_VEHICLE","STREAMING::SET_FOCUS_POS_AND_VEL","STREAMING::CLEAR_FOCUS"
};
static vise_status_t invoke(void*, uint64_t which, vise_native_ctx_v1* c) {
    assert(c->size == sizeof(*c));
    c->return_count = 1;
    if(which != 1 && which != 3 && which < 10) {
        assert(c->arg_count >= 2 && c->args[1] == (c->args[0]==10 ? actorGeneration : 222));
        if(which == 8 || which == 9) assert(c->args[0] == 20);
    }
    switch(which) {
    case 1: assert(!c->arg_count); c->return_count = 2;
            if(playing){ c->returns[0] = 10; c->returns[1] = actorGeneration; } break;
    case 2: c->returns[0] = 1; break;
    case 3: assert(c->arg_count == 1 && !c->args[0]); c->returns[0] = 0x072B3FF4; break;
    case 4: c->returns[0] = hp; break;
    case 5: c->returns[0] = 200; break;
    case 6: c->returns[0] = stars; break;
    case 7: assert(c->arg_count == 3 && !c->args[2]);
            c->return_count = 2; c->returns[0] = 20; c->returns[1] = 222; break;
    case 8: if(fail_speed) return VISE_ERR_UNAVAILABLE;
            c->returns[0] = std::bit_cast<uint32_t>(25.f); break;
    case 9: c->returns[0] = std::bit_cast<uint32_t>(engine); break;
    case 10: assert(!c->arg_count); c->returns[0] = std::bit_cast<uint32_t>(fail_speed ? 111.f : float(value)); break;
    case 11: c->returns[0] = 2; break;
    case 12: c->returns[0] = !fail_speed; break;
    case 13: c->returns[0] = 0xD058819F; break;
    case 14: assert(!fail_speed); c->return_count = 2; c->returns[0] = 33; c->returns[1] = 222; break;
    case 15: assert(c->arg_count == 4 && c->args[0] == 10 && c->args[2] == 33);
             c->returns[0] = 1; break;
    case 16: assert(c->arg_count == 3); c->return_count = 2;
             if(c->args[0]==20) { c->returns[0]=location; c->returns[1]=altitude; break; }
             c->returns[0] = std::bit_cast<uint32_t>(c->args[0] == 10 ? 4.f : 21.f); break;
    case 17: assert(c->arg_count == 2); c->returns[0] = 1; break;
    case 18: case 19: case 20:
        assert(c->arg_count == 1 && c->args[0]); c->returns[0] = which == 19; break;
    case 21: assert(!c->arg_count); c->returns[0] = locked; break;
    case 22: assert(c->arg_count == 2 && !c->args[1] && c->args[0] <= 100);
             ++writes; value = unsigned(c->args[0]); break;
    case 23: assert(c->arg_count==7 && c->args[0]==10 && c->args[2]==200 && !c->args[6]);
             hp=200; ++events; break;
    case 24: assert(c->arg_count==3 && c->args[2]<6); c->returns[0]=std::bit_cast<uint32_t>(hasVest?100.f:-1.f); break;
    case 25: assert(c->arg_count==5 && c->args[0]==10 && c->args[3]==armour && !c->args[4]);
             if(++armour==6) ++events; break;
    case 26: assert(c->arg_count==2); c->returns[0]=std::bit_cast<uint32_t>(float(armour)*100.f); break;
    case 57: assert(scene && c->arg_count==4); break;
    case 58: assert(!scene && !c->arg_count); break;
    case 27: assert(c->arg_count==2 && c->args[0]==10); stars=0; ++events; break;
    case 28: assert(c->arg_count==2 && c->args[0]==20); ++events; break;
    case 29: assert(c->arg_count==3 && c->args[0]==20 && c->args[2]==tyres); ++tyres; break;
    case 30: case 31: case 32: case 33:
        assert(c->arg_count==3 && c->args[0]==20 && c->args[2]==std::bit_cast<uint32_t>(1.f));
        if(which==30) engine=1.f;
        if(which==33) ++events;
        break;
    case 34: assert(c->arg_count==3 && c->args[0]==10 && c->args[2]<=1); ++events; break;
    case 35: assert(c->arg_count==4 && !c->args[1] && !c->args[2] && c->args[3]==1);
             hour=unsigned(c->args[0]); ++events; break;
    case 36: c->returns[0]=hour; break;
    case 37: assert(c->arg_count==4 && c->args[0] && c->args[0]==c->args[1] && !c->args[2] && c->args[3]==1);
             ++events; break;
    case 40: c->returns[0]=pin; break;
    case 41: assert(pin); c->return_count=2; c->returns[0]=std::bit_cast<uint32_t>(500.f); break;
    case 42:
        assert(c->arg_count==4 && !(c->args[3]&15));
        *reinterpret_cast<float*>(c->args[2])=10.f;
        reinterpret_cast<float*>(c->args[3])[2]=1.f;
        c->returns[0]=1; break;
    case 43: assert(c->arg_count==3); *reinterpret_cast<float*>(c->args[2])=20.f;
             c->returns[0]=submerged; break;
    case 44: assert(c->arg_count==2); break;
    case 45: c->returns[0]=scene; break;
    case 47: c->returns[0]=0; break; // Readiness may lag usable ground collision.
    case 46: assert(!scene && c->arg_count==4); scene=true; c->returns[0]=1; break;
    case 48: assert(scene); scene=false; break;
    case 49: assert(c->arg_count==8 && c->args[0]==20 && !submerged && scene && pin);
             pin=false; // Reaching the destination clears the marker before verification.
             location=c->args[2]; altitude=c->args[3];
             assert(altitude==std::bit_cast<uint32_t>(11.f)); ++events; break;
    case 50: assert(c->arg_count==2); c->returns[0]=0; break;
    case 51: case 52: case 54: assert(c->arg_count==1); c->returns[0]=c->args[0]==vehicleModel; break;
    case 53: assert(c->arg_count==1 && c->args[0]==vehicleModel); break;
    case 55: assert(c->arg_count==1 && c->args[0]==vehicleModel); ++releases; break;
    case 56: assert(c->arg_count==4 && c->args[0]==vehicleModel && !submerged);
             c->returns[0]=1; ++events; break;
    default: assert(false);
    }
    return VISE_OK;
}

int main(int argc, char** argv) {
    HMODULE lib = LoadLibraryW(L"dist\\ViceLink.asi");
    assert(lib);
    auto init = std::bit_cast<vise_plugin_entry_fn>(GetProcAddress(lib, "vise_plugin_init"));
    auto stop = std::bit_cast<vise_plugin_shutdown_fn>(GetProcAddress(lib, "vise_plugin_shutdown"));
    assert(init && stop);
    vise_host_api_v1 api{};
    api.size = sizeof(api); api.abi_major = VISE_ABI_MAJOR; api.abi_minor = VISE_ABI_MINOR;
    api.query_capability = [](void*,vise_str_view_t,int32_t* v){ *v = 1; return VISE_OK; };
    api.target_image = [](void*,vise_target_image_info_v1* out){
        out->build = {build, std::strlen(build)}; return VISE_OK;
    };
    api.log = [](void*,vise_log_level_t,vise_str_view_t){};
    api.register_tick = [](void*,vise_tick_fn fn,void* u,vise_handle_t* h){
        tick = fn; cookie = u; h->id = ++id; return VISE_OK;
    };
    api.unregister_tick = [](void*,vise_handle_t){ tick = nullptr; return VISE_OK; };
    api.resolve_native_name = [](void*,vise_str_view_t name,uint64_t* resolved) {
        const std::string_view key(name.data,name.len);
        assert(!key.starts_with("SCRIPT::_SAVEGAME_"));
        for(unsigned i=0; i<sizeof(getters)/sizeof(*getters); i++)
            if(getters[i] && key==getters[i]) { *resolved = i+1; return VISE_OK; }
        return VISE_ERR_NOT_FOUND;
    };
    api.invoke_native = invoke;
    vise_plugin_info_v1 info{};
    assert(init(nullptr, &info) == VISE_ERR_ABI_MISMATCH);
    build = "other"; assert(init(&api, &info) == VISE_ERR_NOT_SUPPORTED); build = "1.0.2.1";
    HANDLE existing = OpenFileMappingW(FILE_MAP_READ, FALSE, L"Local\\ViceLink.Telemetry.2");
    if(existing) { CloseHandle(existing); puts("Close the live session before running tests."); return 2; }
    assert(init(&api, &info) == VISE_OK && tick);
    HANDLE map = OpenFileMappingW(FILE_MAP_READ, FALSE, L"Local\\ViceLink.Telemetry.2");
    auto* data = static_cast<volatile uint64_t*>(MapViewOfFile(map, FILE_MAP_READ, 0, 0, 24));
    assert(data);
    if(argc>1 && std::string_view(argv[1])=="menu") {
        pin=true;
        for(int i=0;i<105 && events<14;i++) { tick(cookie,.12); Sleep(115); }
        for(int i=0;i<4;i++) { tick(cookie,.12); Sleep(115); }
        assert(events==14 && !scene && releases==1 && hp==200 && stars==0 && engine==1.f && hour==6 && tyres==8 && armour==6);
        assert(writes==0);
        stop(&api);
        UnmapViewOfFile(const_cast<uint64_t*>(data)); CloseHandle(map); FreeLibrary(lib);
        return 0;
    }
    const bool approval = argc>1 && std::string_view(argv[1])=="sync";
    if(approval) {
        for(int i=0; i<45 && !writes; ++i) { tick(cookie,.12); Sleep(120); }
        assert(writes==1 && value==80);
        for(int i=0;i<8;i++) { tick(cookie,.12); Sleep(120); }
        assert(writes==1);
        stop(&api);
        UnmapViewOfFile(const_cast<uint64_t*>(data)); CloseHandle(map); FreeLibrary(lib);
        puts("PASS: verified host transfer via the real bridge");
        return 0;
    }
    for(int i=0; i<(argc>1 ? 55 : 1); ++i) {
        tick(cookie, .12);
        assert(uint32_t(*data) == (1u | 75u<<2 | 3u<<9 | 1u<<12 | 90u<<13 | 83u<<23 | 1u<<30));
        assert(uint32_t(data[2]) == GetCurrentProcessId() && (data[2]>>32)!=0 && (data[1]>>32) == (data[0]>>32));
        assert(uint32_t(data[1]) == (76u | 3u<<7 | 2u<<9 | 2u<<11 | 1u<<13 | 2u<<14 | 17u<<16));
        Sleep(120);
    }
    assert(!writes && !events);
    HANDLE actions=OpenFileMappingW(FILE_MAP_WRITE,FALSE,L"Local\\ViceLink.Menu.2");
    assert(actions);
    auto* a=static_cast<LONG64*>(MapViewOfFile(actions,FILE_MAP_WRITE,0,0,48));
    assert(a && (a[3]&4095)==4095);
    const auto context=uint32_t(a[3])&0xffff0000u;
    auto bad=[&](uint32_t bits,DWORD when){
        InterlockedExchange64(a+1,(LONG64(when)<<32)|bits);
        tick(cookie,.12); Sleep(120); assert(!events);
    };
    bad(context|0xa101,GetTickCount()-2000);
    bad(context|0xa201,GetTickCount());
    bad((context^0x10000)|0xa101,GetTickCount());
    bad(context|0xa10d,GetTickCount());
    bad(context|0xa101,GetTickCount()-200);
    auto step=[](){ tick(cookie,.12); Sleep(115); };
    hasVest=false;
    a[1]=LONG64((uint64_t(GetTickCount())<<32)|context|0xa102u);
    step(); assert(!armour && DWORD(a[2])==5); hasVest=true;
    puts("PASS: missing vest reports unavailable without writing any zone");
    pin=true; step();
    auto requestPin=[&]() {
        DWORD t=GetTickCount();
        a[5]=LONG64((uint64_t(t)<<32)|t);
        a[1]=LONG64((uint64_t(t)<<32)|(uint32_t(a[3])&0xffff0000u)|0xa10du);
        step(); assert(scene);
    };
    requestPin(); submerged=true;
    for(int i=0;i<10;i++) { a[5]=(a[5]&~0xffffffffLL)|GetTickCount(); step(); assert(!events); }
    pin=false; step();
    assert(!events && !scene && DWORD(a[2])==7); submerged=false; pin=true; step();
    requestPin(); a[5]=0; step(); assert(!events && !scene && DWORD(a[2])==3);
    pin=false; step();
    puts("PASS: unsafe ground, lost marker and expired link cancel teleport");
    UnmapViewOfFile(a); CloseHandle(actions);
    puts("PASS: stale, wrong role, vehicle context, invalid action and replay");
    HANDLE ctrl = OpenFileMappingW(FILE_MAP_WRITE,FALSE,L"Local\\ViceLink.Bond.2");
    assert(ctrl);
    auto* box = static_cast<LONG64*>(MapViewOfFile(ctrl, FILE_MAP_WRITE, 0, 0, 32));
    assert(box && box[0] == GetCurrentProcessId());
    auto submit = [&](DWORD when, unsigned current, unsigned target, unsigned hero) {
        auto cmd = (uint64_t(when) << 32) | 0x564c0000 | (target << 9) | (current << 2) | hero;
        InterlockedExchange64(box+1, LONG64(cmd));
        tick(cookie,.12); Sleep(120);
    };
    box[3]=LONG64(data[2]>>32);
    playing=false; step(); assert((data[2]>>32)==0);
    playing=true; step(); assert((data[2]>>32)!=uint64_t(box[3]));
    submit(GetTickCount(),76,80,1);
    assert(!writes && DWORD(box[2])==2);
    box[3]=LONG64(data[2]>>32);
    ++actorGeneration; step(); assert((data[2]>>32)!=uint64_t(box[3]));
    submit(GetTickCount(),76,80,1);
    assert(!writes && DWORD(box[2])==2);
    hp=0; step(); assert((data[2]>>32)==0);
    hp=150; step(); assert((data[2]>>32)!=0);
    puts("PASS: missing, replaced or dead player revokes approval without save-system calls");
    box[3]=LONG64(data[2]>>32);
    locked = true;
    submit(GetTickCount(),76,80,1);
    assert(!writes && DWORD(box[2]) == 2);
    locked = false;
    submit(GetTickCount()-3000,76,80,1);
    submit(GetTickCount(),72,80,1);
    submit(GetTickCount(),76,80,2);
    assert(!writes);
    const auto stamp = GetTickCount();
    submit(stamp,76,80,1);
    assert(writes==1 && value==80);
    tick(cookie,.12); Sleep(120);
    assert(DWORD(box[2])==1 && DWORD(uint64_t(box[2])>>32)==stamp);
    submit(stamp,80,84,1);
    assert(writes==1 && value==80);
    UnmapViewOfFile(box); CloseHandle(ctrl);
    puts("PASS: explicit +4, verified readback, duplicate, stale, lock, role and baseline guards");
    fail_speed = true; tick(cookie,.12); assert(((*data >> 13) & 1023) == 1023);
    assert((data[1] & 127) == 127 && ((data[1] >> 11) & 3) == 0 && uint16_t(data[1]>>16) == 65535);
    Sleep(120); playing = false; tick(cookie,.12); assert(!uint32_t(*data));
    stop(&api); assert(!tick && *data == 0);
    UnmapViewOfFile(const_cast<uint64_t*>(data)); CloseHandle(map); FreeLibrary(lib);
    puts("PASS: ABI, target, player, partner, grouping, missing data and shutdown");
}
