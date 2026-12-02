# Porting and screen creation

BIOS owns the configuration. A board adapter validates pins, initializes only assigned buses, and installs service callbacks after successful initialization. Never pass
-1 to a driver that interprets it as a default pin. Avoid implicit filesystem formatting. A display presenter must consume RGB565 pixels synchronously or copy them before
 returning. Allocate surfaces according to available heap/PSRAM; the portable limit is not a guarantee of available memory.

Example (inside your distro, not part of the headless default):

```cpp
struct ExampleScreen : SYNAPSE::APP {
    void draw(SYNAPSE::GPU::Surface& s) override {
        s.clear(theme.background);
        s.rect(10,10,40,20,theme.accent);
    }
};
// After BIOS boot:
synapse.gpu.frameBuffer.create(240,320);
synapse.TaskManager.registerApp(2,"Workspace",[](){
    return std::unique_ptr<SYNAPSE::APP>(new ExampleScreen);
});
synapse.TaskManager.launchApp(2);
```

The next tock instantiates the app, calls build and focus, then draws it. Set exitRequested to request deferred destruction. Sprites are released by owner address.
Scheduled callbacks are not automatically owned by an APP: cancel them in close before destruction, especially callbacks capturing this. Do not retain raw pointers to
closed apps. OSKB is a modal edit transaction; the distro must provide a visible keyboard and route key events. Touch coordinates must be transformed by the board adapter
 before dispatch to TaskManager.touch. The core does not poll sensor.touch automatically. The optional storage, audio, haptics, communications and image callbacks must be
 checked for availability before invocation. All callbacks run on the same cooperative loop unless a distro explicitly implements synchronization.

## Legacy migration
Legacy names BIOS, GPU, Foundry, APP, TaskScheduler, TaskManager, STORAGE, COMMS, Sensor, Audio and OSKB are retained conceptually. Legacy global stealth, archive,
registry and chronos references must be adapted to the new owner. The legacy APP's rich widgets and rendering APIs are not drop-in compatible. The new primitive widgets
are data/interaction building blocks, not fully rendered legacy controls.
