#pragma once
/* SYNAPSE OS FOUNDATION — Synaptix Lab / Blake Crawford
 * Development preview. Original authorship retained; distribution license pending.
 *
 * SCOPE AND OWNERSHIP
 * The operating system is a composition of nested resource owners. BIOS is the
 * entry point, not the application. Each subsystem owns its state and exposes
 * a small contract. Applications request services instead of initializing buses
 * or taking ownership of the physical display. All callbacks run cooperatively
 * on the main loop; they must return promptly. No interrupt may call the UI.
 * This portable foundation reconstructs the architecture, not the legacy ABI.
 */
#include <cstdint>
#include <cstddef>
#include <functional>
#include <string>
#include <vector>
#include <array>
#include <memory>
#include <algorithm>
#include <utility>

struct SYNAPSE {
    /* BIOS pin map: -1 means disconnected, never a request for default pins.
     * Board adapters must validate actual GPIO capabilities and conflicts. */
    struct BIOS {
        struct Pins {
            int sda=-1,scl=-1,auxSda=-1,auxScl=-1;
            int sck=-1,miso=-1,mosi=-1,sdCS=-1;
            int displayCS=-1,displayDC=-1,displayReset=-1,backlight=-1;
            int touchIRQ=-1,touchReset=-1,uartRX=-1,uartTX=-1;
            int i2sBCK=-1,i2sWS=-1,i2sIn=-1,i2sOut=-1;
            int power=-1,button=-1,battery=-1,trigger=-1,led=-1,haptic=-1;
        } pins;
        bool ready=false;
        static bool assigned(int pin) { return pin>=0; }
        void bootSequence(SYNAPSE& os) {
            if (ready) { return; }
            os.TaskManager.owner=&os;
            ready=true;
        }
    } system;

    /* CHRONOS: fixed-capacity cooperative scheduler. Unsigned subtraction
     * tolerates millis rollover. Copy the callback before invocation so a task
     * can cancel itself safely. No catch-up bursts after a slow frame. */
    struct TaskScheduler {
        struct Task { bool enabled=false; uint32_t interval=0,last=0; std::string name; std::function<void()> callback; };





       std::array<Task,60> tasks{};
       int addTask(const std::string& name,uint32_t interval,std::function<void()> fn,uint32_t now) {
           if (!fn || !interval || interval>0x7fffffffU) { return -1; }
           for (size_t i=0;i<tasks.size();++i) {
               if (!tasks[i].enabled) { tasks[i]=Task{true,interval,now,name,std::move(fn)}; return int(i); }
           }
           return -1;
       }
       void deleteTask(int id) { if (id>=0 && size_t(id)<tasks.size()) { tasks[id]=Task{}; } }
       void tock(uint32_t now) {
           for (auto& task:tasks) {
               if (task.enabled && uint32_t(now-task.last)>=task.interval) {
                   task.last=now; auto fn=task.callback; if (fn) { fn(); }
               }
           }
       }
   } chronos;

   /* GPU / FOUNDRY: a logical RGB565 surface, independent of display driver.
    * Sprites belong to app addresses. Compositing clips to the framebuffer.
    * The presenter receives a borrowed pixel buffer valid during the call.
    * No physical display is required to instantiate a screen. */
   struct GPU {
       struct Surface {
           int w=0,h=0; std::vector<uint16_t> pixels;
           bool create(int width,int height) {
                if (width<=0 || height<=0 || width>2048 || height>2048 || size_t(width)*height>1048576) { return false; }
                pixels.assign(size_t(width)*height,0); w=width; h=height; return true;
           }
           void clear(uint16_t c) { std::fill(pixels.begin(),pixels.end(),c); }
           void pixel(int x,int y,uint16_t c) { if (x>=0 && y>=0 && x<w && y<h) { pixels[size_t(y)*w+x]=c; } }
           void rect(int x,int y,int width,int height,uint16_t c) {
                for (int j=0;j<height;++j) { for (int i=0;i<width;++i) { pixel(x+i,y+j,c); } }
           }
       } frameBuffer;
       struct Foundry {
           struct Sprite { bool used=false,visible=true; int owner=-1,x=0,y=0,z=0; Surface image; };
           std::array<Sprite,32> sprites{};
           int create(int owner,int w,int h,int x=0,int y=0,int z=0) {
                for (size_t i=0;i<sprites.size();++i) {
                    auto& s=sprites[i]; if (!s.used && s.image.create(w,h)) { s.used=true;s.owner=owner;s.x=x;s.y=y;s.z=z;return int(i); }
                }
                return -1;
           }
           void releaseOwner(int owner) { for (auto& s:sprites) { if (s.used && s.owner==owner) { s=Sprite{}; } } }
       } foundry;
       std::function<void(const Surface&)> present;
       void render(int owner) {
           std::vector<const Foundry::Sprite*> order;
           for (auto& s:foundry.sprites) { if (s.used && s.visible && s.owner==owner) { order.push_back(&s); } }





            std::stable_sort(order.begin(),order.end(),[](const Foundry::Sprite* a,const Foundry::Sprite* b){return a->z<b->z;});
            for (auto s:order) { for (int y=0;y<s->image.h;++y) { for (int x=0;x<s->image.w;++x) {
frameBuffer.pixel(s->x+x,s->y+y,s->image.pixels[size_t(y)*s->image.w+x]); } } }
            if (present) { present(frameBuffer); }
        }
    } gpu;

    /* APP: each instance owns its UI and lifecycle. Build once on launch,
     * focus/blur on navigation, tock while foreground or explicitly background.
     * Exit requests are deferred until callbacks have returned. */
    struct APP {
        struct TouchPoint { int x=0,y=0,w=0,h=0; bool contains(int px,int py) const { return px>=x && py>=y && px-x<w && py-y<h; } };
        struct Button : TouchPoint { std::string label; std::function<void()> action; };
        struct Trigger : Button {};
        struct Medallion : Button {};
        struct ProgressBar { float value=0; void set(float v) { value=std::max(0.f,std::min(1.f,v)); } };
        struct EditableField { std::string value; size_t limit=128; };
        struct TabSystem { size_t active=0,count=0; bool select(size_t i) { if (i>=count) { return false; } active=i;return true; } };
        struct TerminalSystem { std::vector<std::string> lines; void print(const std::string& s) { if (lines.size()>=64) { lines.erase(lines.begin()); }
lines.push_back(s); } };
        struct radioWheel { float value=0; void rotate(float delta) { value+=delta; } };
        struct Theme { uint16_t background=0,foreground=0xffff,accent=0x07ff; } theme;
        std::vector<Button> buttons;
        SYNAPSE* os=nullptr; int foundryOwner=-1; bool background=false,exitRequested=false;
        virtual ~APP()=default;
        virtual void build() {}
        virtual void focus() {}
        virtual void blur() {}
        virtual void tock(uint32_t) {}
        virtual void draw(GPU::Surface& surface) { surface.clear(theme.background); }
        virtual void touch(int x,int y) {
            for (auto it=buttons.rbegin();it!=buttons.rend();++it) { if (it->contains(x,y)) { auto fn=it->action; if (fn) { fn(); } return; } }
        }
        virtual void close() {}
    };

    /* OSKB: modal text editor. The field stays owned by the app. Editing is
     * transactional: OK commits, cancel discards. No artwork dependencies.
     * A board UI adapter must draw the keys and route key events here. */
    struct OSKB {
        enum class Mode { Letters,Numbers,Symbols } mode=Mode::Letters;
        bool visible=false,shift=false; int owner=-1; size_t limit=0;
        std::string draft; std::function<void(const std::string&)> commit;
        void open(int address,const std::string& value,size_t max,std::function<void(const std::string&)> fn) {
owner=address;limit=max;draft=value.substr(0,max);commit=std::move(fn);visible=true;shift=false;mode=Mode::Letters; }
        void key(char c) { if (visible && draft.size()<limit) { if (shift && c>='a' && c<='z') { c=char(c-'a'+'A'); } draft+=c;shift=false; } }
        void backspace() { if (visible && !draft.empty()) { draft.pop_back(); } }
        void transform() { mode=Mode((int(mode)+1)%3); }
        void cancel() { visible=false;owner=-1;commit={};draft.clear(); }
        void ok() { if (visible) { auto fn=commit;auto value=draft;cancel();if (fn) { fn(value); } } }





    } oskb;

    /* REGISTER / ARCHIVE: factories construct independent APP instances.
     * The manager owns them through unique_ptr. No global model applications.
     * Navigation is queued to prevent destruction inside an app callback. */
    struct TaskManagerType {
        struct AppRegistry { std::string name; std::function<std::unique_ptr<APP>()> factory; };
        std::array<AppRegistry,40> registry{};
        std::array<std::unique_ptr<APP>,40> archive{};
        SYNAPSE* owner=nullptr; int focusedAppAddress=-1,pending=-1;
        bool registerApp(int id,const std::string& name,std::function<std::unique_ptr<APP>()> factory) {
            if (id<0 || size_t(id)>=registry.size() || !factory || archive[id]) { return false; }
            registry[id]={name,std::move(factory)};return true;
        }
        bool launchApp(int id) { if (id<0 || size_t(id)>=registry.size() || !registry[id].factory) { return false; } pending=id;return true; }
        void tock(uint32_t now) {
            if (!owner) { return; }
            if (pending>=0) {
                int id=pending;pending=-1;
                if (!archive[id]) { auto app=registry[id].factory();if (app) { app->os=owner;app->foundryOwner=id;archive[id]=std::move(app);archive[id]->build(); } }
                if (archive[id] && focusedAppAddress!=id) {
                    if (focusedAppAddress>=0 && archive[focusedAppAddress]) { archive[focusedAppAddress]->blur(); }
                    owner->oskb.cancel();focusedAppAddress=id;archive[id]->focus();
                }
            }
            for (size_t i=0;i<archive.size();++i) {
                auto& app=archive[i];if (!app) { continue; }
                if (int(i)==focusedAppAddress || app->background) { app->tock(now); }
                if (app->exitRequested) { if (owner->oskb.owner==int(i)) { owner->oskb.cancel(); } app->close();owner->gpu.foundry.releaseOwner(int(i));app.reset();if
(focusedAppAddress==int(i)) { focusedAppAddress=-1; } }
            }
        }
        void draw() { if (owner && focusedAppAddress>=0 && archive[focusedAppAddress]) {
archive[focusedAppAddress]->draw(owner->gpu.frameBuffer);owner->gpu.render(focusedAppAddress); } }
        void touch(int x,int y) { if (owner && !owner->oskb.visible && focusedAppAddress>=0 && archive[focusedAppAddress]) { archive[focusedAppAddress]->touch(x,y); } }
    } TaskManager;

    /* Optional service contracts. These are deliberately not fake drivers.
     * A missing callback means unavailable. Board code supplies real adapters.
     * Storage must not format media implicitly. Audio buffers are borrowed.
     * Sensor values require explicit success; zero is a valid measurement. */
    struct STORAGE {
        std::function<bool(const std::string&,std::vector<uint8_t>&)> read;
        std::function<bool(const std::string&,const std::vector<uint8_t>&)> write;
    } storage;
    struct COMMS {
        std::function<bool(uint8_t,const std::vector<uint8_t>&,std::vector<uint8_t>&)> i2c,auxI2c;
        std::function<bool(const std::vector<uint8_t>&)> uart,radio;
    } network;
    struct Sensor { std::function<bool(const std::string&,float&)> sample; std::function<bool(int&,int&)> touch; } sensor;





     struct Audio { std::function<bool(const int16_t*,size_t)> pcm; std::function<bool(unsigned,unsigned)> tone; } soundsystem;
     struct Haptics { std::function<bool(unsigned,unsigned)> pulse; } haptics;
     struct ImageDecoder { std::function<bool(const std::vector<uint8_t>&,GPU::Surface&)> decode; } synpng;
     void tock(uint32_t now) { if (system.ready) { chronos.tock(now);TaskManager.tock(now);TaskManager.draw(); } }
};
