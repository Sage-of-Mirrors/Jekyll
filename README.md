**This project is a work in progress. All language in this readme reflects planned functionality.**

# Jekyll

Jekyll is a 3D graphics tool that works with 3D model formats designed for Flipper, the GPU used by both the GameCube and the Wii.

# Goals
* Provide a hardware-accurate way to view and inspect GameCube- and Wii-era 3D assets in detail.
* Provide a tool for modders to quickly preview and modify the materials of custom 3D assets without the need to check the assets in-game.

# Roadmap
## Current To Do
✔️ Set up the repository with libchirp, SDL3, WebGPU, and Dear ImGui

✔️ Open an SDL3 window and render the Dear ImGui demo widget

❌️ Render a triangle via WebGPU

❌️ Parse a CHIRP file (.chirb/.chirm) selected through a file dialog

❌️ Prepare a parsed CHIRP file for rendering via libchirp-render

❌️ Render a simple CHIRP file

## Future Plans
* Design and implement material editor UI, likely node-based, with inspiration from Unreal Engine's material editor
* Create a render module system to handle game- or engine-specific rendering quirks, possibly with option for dependencies (e.g. `render-tww` depending on `render-j3d`)

# Credits
Eternal gratitude to many awesome people, including but not limited to, and in no particular order:

* LordNed
* XDaniel
* Jasper
* Antidote
* JoshuaMK
* encounter
* thakis
* arookas

We stand on the shoulders of giants.
