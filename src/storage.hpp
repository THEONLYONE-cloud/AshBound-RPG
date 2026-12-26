#pragma once
#include <charconv>
#include <filesystem>
#include <fstream>
#include <optional>
#include <string>

namespace fs = std::filesystem;
fs::path chapterFolder();
bool writeSafely(const fs::path& file, const std::string& text);
std::string fontFile(const char* name);

namespace chapter {

struct Settings {
    bool fullscreen = false;
    bool reduced = false;
};

enum class FileState { Empty, Valid, Invalid };

struct Checkpoint {
    FileState state = FileState::Empty;
    int x=280, y=523;
    Room room=Court;
    int visited=1;
    bool gap=false,core=false,lift=false,lit=false,cleared=false; int span=0; bool firstDown=false; int pipes=0; bool defeated=false;
    int weapons=0; // 0 blade only, 1 both with blade equipped, 2 hammer equipped
    bool chronobell=false;
};

struct Storage {
    fs::path folder;
    fs::path saveFile() const { return folder / "metroidvania.json"; }
    fs::path settingsFile() const { return folder / "display.cfg"; }

    // Limit the preview to its own schema. Preserve unknown saves on disk.
    Checkpoint legacy() const {
        if (folder.empty()) return {};
        auto file = saveFile();
        std::error_code ec;
        if (!fs::exists(file,ec) && !ec) return {};
        const Checkpoint invalid{FileState::Invalid};
        if (fs::file_size(file,ec)>256 || ec) return invalid;
        std::ifstream in(file,std::ios::binary);
        std::string data;
        if (!std::getline(in,data,'\0') || !in.eof()) return invalid;
        std::string prefix = R"({"version":1,"checkpoint":"courtyard_gate","x":)";
        if (!data.starts_with(prefix) || !data.ends_with("}\n")) return invalid;
        int position = 0;
        const char* end = data.data()+data.size()-2;
        auto parsed = std::from_chars(data.data()+prefix.size(),end,position);
        if (parsed.ec!=std::errc{} || parsed.ptr!=end || position<64 || position>1216)
            return invalid;
        return {FileState::Valid, position};
    }

    fs::path worldFile() const {return folder/"chapter-v4.json";}
    static std::string encode(const Checkpoint& c,bool current=true){
        std::string out=current?"{\"version\":4":"{\"version\":3";
        out+=",\"room\":"+std::to_string(c.room)+",\"x\":"+std::to_string(c.x)+
          ",\"y\":"+std::to_string(c.y)+",\"visited\":"+std::to_string(c.visited)+
          ",\"gap\":"+std::to_string(c.gap)+",\"core\":"+std::to_string(c.core)+
          ",\"lift\":"+std::to_string(c.lift);
        if(current)out+=",\"lamp\":"+std::to_string(c.lit)+",\"cleared\":"+std::to_string(c.cleared);
        if(current && c.firstDown)out+=",\"firstDown\":1";
        if(current && c.defeated)out+=",\"keeper\":1";
        if(current && c.chronobell)out+=",\"bell\":1";
        if(current && c.weapons)out+=",\"weapons\":"+std::to_string(c.weapons);
        if(current && c.pipes)out+=",\"pipes\":"+std::to_string(c.pipes);
        if(current && c.span)out+=",\"span\":"+std::to_string(c.span);
        return out+"}\n";
    }
    bool saveWorld(const Checkpoint& c) const {
        if(folder.empty())return false;
        auto bytes=encode(c);
        return parse(bytes,true).state==FileState::Valid && writeSafely(worldFile(),bytes);
    }
    Checkpoint readCheckpoint() const {
        if(folder.empty())return {};
        std::error_code err;
        bool current=fs::exists(worldFile(),err);
        if(err)return {FileState::Invalid};
        auto path=current?worldFile():folder/"traversal-v3.json";
        if(!current && !fs::exists(path,err) && !err)return legacy();
        Checkpoint bad{FileState::Invalid};
        if(fs::file_size(path,err)>256 || err)return bad;
        std::ifstream in(path,std::ios::binary);
        std::string data;
        if(!std::getline(in,data,'\0') || !in.eof())return bad;
        return parse(data,current);
    }
    static Checkpoint parse(std::string data,bool current){
        const Checkpoint bad{FileState::Invalid};
        int version,r,x,y,v,g,c,l,lit=0,cleared=0;
        int fields=sscanf_s(data.c_str(),
            "{\"version\":%1d,\"room\":%1d,\"x\":%4d,\"y\":%3d,\"visited\":%1d,\"gap\":%1d,\"core\":%1d,\"lift\":%1d,\"lamp\":%1d,\"cleared\":%1d",
            &version,&r,&x,&y,&v,&g,&c,&l,&lit,&cleared);
        if(fields!=(current?10:8))return bad;
        if(r<0 || r>(current?int(Valve):2) || v>7 || !(v&1) || !(v&(1<<std::min(r,int(Pump)))) || (l&&!c) || (c&&!(v&4)) || (g&&!(v&2)))return bad;
        if(!stable(Room(r),x,y) || (r==Gallery && x>=GapRight && !c))return bad;
        Checkpoint result{FileState::Valid,x,y,Room(r),v,bool(g),bool(c),bool(l)};

        result.lit=lit;
        result.cleared=cleared;
        result.chronobell=data.find("\"bell\":1")!=std::string::npos;
        result.defeated=data.find("\"keeper\":1")!=std::string::npos;
        if(result.defeated && !(v&4))return bad;
        if(data.find("\"weapons\":1")!=std::string::npos)result.weapons=1;
        if(data.find("\"weapons\":2")!=std::string::npos)result.weapons=2;
        auto mark=data.find("\"pipes\":");
        if(mark!=std::string::npos && mark+8<data.size())result.pipes=data[mark+8]-'0';
        if(result.pipes<0 || result.pipes>9 || (result.pipes && !(v&4)))return bad;
        if(r>=Stairs && (result.pipes<2*(r-Stairs) || result.pipes>2*(r-Stairs)+2))return bad;
        result.firstDown=current && !cleared && data.find("\"firstDown\":1")!=std::string::npos;
        if(current && data.ends_with("\"span\":1}\n"))result.span=1;
        if(current && data.ends_with("\"span\":2}\n"))result.span=2;
        return encode(result,current)==data ? result : bad;
    }
    Settings readSettings() const {
        if (folder.empty()) return {};
        std::ifstream in(settingsFile());
        int screen, motion;
        if (in >> screen >> motion && (screen==0 || screen==1) && (motion==0 || motion==1))
            return {screen==1,motion==1};
        return {};
    }

    bool writeSettings(Settings prefs) const {
        return !folder.empty() && writeSafely(settingsFile(),
            std::to_string(prefs.fullscreen)+" "+std::to_string(prefs.reduced)+"\n");
    }
};
} // namespace chapter
