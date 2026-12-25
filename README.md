# xc1fsr

Presenting to you exlaunch plugin injecting FSR 3.1 to Xenoblade Chronicles Definitive Edition 2.0.0, tested on 4GB Nintendo Switch. If it doesn't work on emulator, i don't care.

Features:

- Heavily optimized FSR 3.1 shaders that specifically target Nintendo Switch, avoiding whenever possible: scratch memory, abundance of registers, supporting resolutions higher than necessary, avoiding per pixel treatment unless necessary, they are adjusted to Xenoblade Chronicles Definitive Edition engine so slapping it on to other games as is won't work, it works by replacing TMAA
- 1080p output in docked mode with FSR 3.1 upscaling 3D rendering from max 728p and true 1080p for UI
- Support up to 120 FPS with dynamic speed
- Frame generation up to 4x, targeting mainly custcenes
- Cutscene filtering so only cutscenes that break above 30 FPS are locked to 30 FPS, you can increase their frame rate only with frame generation
- Dynamic resolution function was replaced to better reflect changes into engine, it adjusts itself to refresh rate and nvn interval
- Uses triple buffer emulator, for 4x frame generation that is increased to quadruple buffer
- Debug menu (access it with combo: ZL + D-pad down) where you can set various settings:
  - AA modes: None, TMAA, TMAA + Sharpening, FSR 3.1
  - FSR settings:
    - Frame generation on/off (requires restart to reserve/free memory), when on:
      - Disable temporarily
      - Mode: cutscenes only or all frames (UI is not frame generated so it's not advised to use it for gameplay unless you don't mind choppy UI movements)
      - Multiplier: 2x, 3x  (targeting 90Hz play), 4x (targeting 120 Hz play)
    - Sharpening (RCAS): off, fixed, adaptive (it uses -0.25 for static pixels and 0.0 for non static pixels)
    - Fixed sharpness (if fixed is set for Sharpening) from -0.25 to 0.50 (anything below 0 is not officially supported by FSR, it introduces color stripes to some objects)
    - Bloom: off, fast (custom reimplementation), original (runs whole tmaa pass to get it so it's more expensive), xc2 fast (only difference is that xc2 uses depth buffer instead of pixels)
    - Shading change (responsible for fade detection): off, on, fast
    - Thin-feature locks (responsible for detection of thin objects): on/off
    - History: bilinear (fast): on/off
    - Stabilize luma: on/off
    - Game sharpness (uses XCDE sharpening shader): 0.00-2.00
  - Game settings:
    - Dynamic resolution
      - Gameplay: on/off
        - Docked and handheld min/max
        - Safety margin (0% means sticking to target framerate which is overshooting pretty often causing framedrops)
      - Cutscenes on/off
        - Docked and handheld min/max
        - Safety margin (0% means sticking to target framerate which is overshooting pretty often causing framedrops)
    - Motion blur: on/off
    - Aniso filtering (requires restart): game (leaves adjusting to game which adjusts it dynamically), 2x, 4x, 8x, 16x
  - Mod settings:
    - 1080p output (requires restart, enabled by default, handheld mode is cropped to 720p so it's not downscaled)
    - VSync interval (sets FPS lock to divisions of current refresh rate): 1-4
    - Statistics overlay (shows FSR and frame generation time it took to render frames between 2 original ones, framerate, current rendering resolution, if cutscene was detected)
    - Save to config.ini
  - Reset to default settings

To get similar performance in docked mode 30 FPS 1080p with FSR 3.1 and default dynamic resolution use at least 1020 CPU/1075 GPU/2131 RAM

Injected plugin shows in right bottom edge "xc1fsr" + version on top of black bar. FPSLocker patch shouldn't be installed next to it.

Tested only until the beginning of Chapter Three.

Known >30 FPS issues that were fixed:

- UI speed
- Weather system and blending (shadow blending issue existed even in vanilla 30 FPS game but was less visible, now it's fixed for every FPS target)
- Particle animation system
- Dynamic resolution logic
- Environment zone blending
- Party members not running after you at higher framerates

Unlike xc2fsr, it was found that this game has huge debug memory block that is almost unused so mod takes almost all of it for itself. So this works on assumption that game will never need debug block bigger than 16 MB (at tests it was only 5 MB used).

Don't abuse frame generation if your GPU can't handle it, it relies on proper framepacing so when GPU won't handle something on time, all generated frames may be dropped from showing on display. Frame generation relies on predictable motion vectors so too fast moving objects may not get interpolated.

Most of the work was done by Claude.

# Build steps

It's really a mess and i don't want to spend time on making this easy to read. Only thing you need to know is that you won't be able to compile shaders without attaching ELF of glslc producing NVN 1.14 or older shaders to included shader compiler.
