<p align="center">
  <img src="assets/logo.png" alt="Snip" width="96">
</p>

<h1 align="center">Snip</h1>

<p align="center">
  A small video editor written in <a href="https://github.com/anomalyco/blood">Blood</a>, with a GPU window for people<br>
  and a built-in <a href="https://modelcontextprotocol.io">MCP</a> server so an AI assistant can edit the same project.
</p>

<p align="center">
  <img src="assets/screenshot-editor.png" alt="The Snip editor: media panel, live preview, inspector and a multi-track timeline" width="900">
</p>

- **One binary, two modes.** `snip.exe` opens the editor. `snip.exe --mcp` serves the same edit functions to an AI over standard input and output.
- **Small.** The executable is about 3 MB. The window uses roughly 150 MB of memory, most of it the GPU/window baseline. Snip never holds video frames: ffmpeg does the decoding and drawing in child processes.
- **Non-destructive.** Your media files are used where they are and are never modified. A project is a list of clips, settings and keyframes.
- **One undo history.** Every edit, whether you made it or the AI did, goes into the same undo list.

---

## Contents

- [Install](#install)
- [The editor](#the-editor)
- [Editing with an AI](#editing-with-an-ai)
- [What you can do to a clip](#what-you-can-do-to-a-clip)
- [The 32 AI tools](#the-32-ai-tools)
- [Export](#export)
- [Build from source](#build-from-source)
- [How it works](#how-it-works)

---

## Install

**Requirements**

| | |
|---|---|
| OS | Windows 10 or 11, x86-64 |
| ffmpeg | `ffmpeg` and `ffprobe` on your `PATH`, plus `ffplay` if you want sound on Space. `winget install Gyan.FFmpeg` installs all three. |

**Get it**

1. Open the [Releases](../../releases) page and download `snip-<version>-windows-x64.zip` (or just `snip.exe`).
2. Optionally check it against `SHA256SUMS.txt`.
3. Run `snip.exe`. There is no installer.

Releases are built by [GitHub Actions](.github/workflows/release.yml) when a version tag is pushed, so the file you download is built from the tagged source.

---

## The editor

<p align="center">
  <img src="assets/screenshot-editor.png" alt="Editor with a clip selected and the inspector open" width="900">
</p>

| Area | What it does |
|---|---|
| **Library tabs** (left) | **Media**: every imported file is a picture card with its name, type and length. Drag files in from Explorer, press *Import*, or copy files and press **Ctrl+V**. **FX**, **Filters** and **Trans**: pick one to apply it to the selected clip. **Layers**: Title, Colour, Gradient and Adjustment layer (an adjustment layer applies its settings to everything below it). **Export**: the file to write and the Export button. |
| **Monitor** (centre) | Play, previous and next frame, and the time under the picture. The real picture, drawn by ffmpeg. While the timeline plays, one ffmpeg draws the next few seconds ahead of the playhead, so the picture keeps the project frame rate (30 frames a second for a 30 fps project). Playback waits about a second at the start to fill that buffer, and the playhead follows the clock, so the sound stays in step. |
| **Inspector** (right) | Tabs for *Move*, *Light*, *Colour*, *FX*, *Key* (green screen and masks) and *Sound*. Every number has `-` and `+` steps and a reset button. |
| **RAM box** (bottom right) | Shows how much memory Snip is using right now, updated every second. Drag it anywhere. |
| **Tools row** | Split, **Extract audio** (copies the selected video's sound onto its own green sound track and silences the video, so each can be trimmed, moved, faded or deleted separately), Move, Trim in and out, Delete, and timeline zoom. |
| **Timeline** | Video tracks (V1, V2, ...) and sound tracks (A1, A2, ...). Each track can be hidden, muted or locked. Tracks higher in the list cover the ones below. |

**Mouse**

- **Drag a picture card onto a track** to place it at that point. The top bar tells you the track and time while you drag. If the spot is taken, Snip first looks for free room, and only then pushes later clips along.
- Press **+** on a card to add the file at the playhead.
- Drag a clip sideways to move it in time, and **up or down to another track**. Higher tracks cover lower ones, so this is how you arrange layers. The top bar tells you where it will land.
- Drag a clip to move it.
- Drag the left or right end of a clip to trim it.
- Clip edges and the playhead snap to each other.

**Keyboard**

| Key | Action |
|---|---|
| `Space` | Play / pause (plays the timeline's sound through `ffplay`) |
| `Left` / `Right` | Step one frame |
| `S` | Split at the playhead |
| `Delete` | Remove the selected clip (later clips stay where they are) |
| `Ctrl+Z` / `Ctrl+Y` | Undo / redo |
| `Ctrl+V` | Import files you copied in Explorer |

---

## Editing with an AI

Snip includes an MCP server. Add it to Claude Code with one command:

```sh
claude mcp add --scope user snip -- C:\path\to\snip.exe --mcp
```

Any other MCP client works the same way: start `snip.exe --mcp` as a stdio server.

**Where is `snip.exe`?** The installer puts it at `%LOCALAPPDATA%\Programs\Snip\snip.exe` (for example `C:\Users\you\AppData\Local\Programs\Snip\snip.exe`). If you downloaded the plain `snip.exe`, use wherever you saved it.

| Agent | How to connect it |
|---|---|
| **Claude Code** | Run `claude mcp add --scope user snip -- "C:\Users\you\AppData\Local\Programs\Snip\snip.exe" --mcp`, then `claude mcp list` should show `snip`. |
| **Claude Desktop** | Open `%APPDATA%\Claude\claude_desktop_config.json` and add the block below, then restart Claude Desktop. |
| **Cursor, VS Code and other editors** | Add the same block to the editor's MCP settings file (Cursor: `.cursor/mcp.json`; VS Code: `.vscode/mcp.json`, where the top-level key is `servers`). |

```json
{
  "mcpServers": {
    "snip": {
      "command": "C:\\Users\\you\\AppData\\Local\\Programs\\Snip\\snip.exe",
      "args": ["--mcp"]
    }
  }
}
```

Then ask the agent something like *"Use Snip: import C:\clips\a.mp4, put it on the timeline and add a title"*. Snip also needs `ffmpeg` on your PATH, and the agent starts `snip.exe --mcp` itself, so you do not have to start anything first.

<p align="center">
  <img src="assets/screenshot-ai-edit.png" alt="The editor after an assistant changed a clip: the header reads 'AI: update_clips' and the preview shows the new look" width="900">
</p>

### Live link

When the editor window is open, `snip --mcp` forwards every tool call to the window, so the assistant edits the project **you are looking at**. The header shows the last thing it did (`AI: update_clips` in the screenshot above), the preview updates, and `Ctrl+Z` undoes any step.

If no window is open, the MCP server keeps its own project in memory, so an assistant can still import, edit and export on its own.

> The live link starts working after the mouse has moved over the window once. The UI toolkit does not run queued work before its first event.

### A typical session

You say: *"Put a.mp4 and b.mp4 one after the other, give the first a teal-and-orange look, add a title that pops in, and export a 720p mp4."*

The assistant calls:

1. `get_project` to see what is on the timeline
2. `import_media` for the two files
3. `edit_batch` with two `add_clip`, an `apply_look` and an `add_title`, so it is one undo step
4. `export`, then `get_status` until it finishes

---

## What you can do to a clip

These are the names the tools and the inspector accept. `list_options` returns the full list with numeric ranges.

| | |
|---|---|
| **Position and size** | Position X/Y, Scale, Rotation, Opacity, Crop, flip, fill frame or fit |
| **Light** | Exposure, Contrast, Highlights, Shadows, Whites, Blacks, Fade |
| **Colour** | Temperature, Tint, Saturation, Vibrance, Hue shift, LUT strength, split tone |
| **Filters** (17) | Teal & orange, Cinema, Golden hour, Fresh, Vivid, Faded film, Retro 70s, Night blue, Cold steel, Pastel, Noir, Silver, Sepia, Forest, Rose, Cyberpunk, Dreamy |
| **Effects** (21) | Blur, Glow, Sharpen, Vignette, Film grain, VHS tape, Glitch, RGB split, Mosaic, Shake, Zoom pulse, Strobe, Wave, Fisheye, Mirror, Mirror x4, Kaleidoscope, Poster, Sketch, Halftone, Negative |
| **Transitions** (28) | Crossfade, Dip to black, Dip to white, Blur fade, Light flash, Wipe (4 directions), Slide (4), Push (4), Zoom in, Zoom out, Spin, Whip pan, Circle open, Circle close, Clock wipe, Blinds, Mosaic, Glitch, Ripple, Film burn |
| **Blend modes** (12) | Normal, Screen, Multiply, Overlay, Add, Lighten, Darken, Soft light, Hard light, Difference, Colour dodge, Colour burn |
| **Masks** | Rectangle, Ellipse, Split, Band, Heart, Star, with feather, rotation and invert |
| **Green screen** | Colour key with similarity, softness and spill removal |
| **Titles** | Font, size, bold, italic, position, and in/out animations: Fade, Slide, Grow, Shrink, Pop, Spin, Drop, Blur, Wipe, Flicker, Typewriter. Malayalam, Hindi, Arabic and other scripts work. |
| **Loop animations** | Pulse, Float, Swing, Shake, Blink, Spin |
| **Keyframes** | Any numeric setting, with easings Smooth, Linear, Ease in, Ease out, Hold, Overshoot, Bounce, Elastic |
| **Speed** | 0.1x to 10x, reverse, and speed ramps: Slow middle, Hero, Bullet, Speed up, Slow down, Fast start, Fast end, Montage |
| **Sound** | Volume, pan, fades, voice changer, noise removal, clear voice, even loudness, bass and treble |

---

## The 32 AI tools

| Group | Tools |
|---|---|
| **Read** | `get_project`, `list_options`, `get_status` |
| **Media** | `import_media`, `remove_silence`, `mark_beats`, `detect_scenes`, `reverse_clip` |
| **Build the timeline** | `add_clip`, `add_title`, `add_captions`, `add_shape`, `update_track` |
| **Change clips** | `update_clips`, `trim_clip`, `split_clips`, `extract_audio`, `delete_clips`, `set_keyframes`, `speed_curve`, `apply_look`, `set_transition` |
| **Project** | `set_project`, `set_markers`, `project_file` |
| **Batching and history** | `edit_batch` (many edits, one undo step), `undo`, `redo` |
| **Show the person** | `playhead` (move the playhead or select clips), `preview_frame` |
| **Output** | `export`, `cancel_export` |

Tool arguments are checked before anything runs. A misspelled or unknown argument is rejected with the list of valid names, so an assistant can correct itself.

---

## Export

`export` renders the timeline with ffmpeg in the background. Formats: **mp4, mov, mkv, webm, gif**, and sound-only **mp3, wav, m4a, flac, ogg**. You can set a start and end, a width, and a quality of low, medium or high. `get_status` reports progress and `cancel_export` stops it.

In the editor, use **Export** at the top right.

---

## Build from source

Snip uses Blood packages (`mcp`, `ui`, `motion`) that live in the Blood workspace, so this repository does not build on its own. Build it inside a Blood checkout:

```sh
# 1. Install Blood (https://github.com/anomalyco/blood) and check out the same release
git clone https://github.com/anomalyco/blood.git
cd blood && git checkout v0.0.30

# 2. Put Snip in the workspace
git clone <this repository> apps/snip

# 3. Test and build
cd apps/snip
blood test
blood build . -o snip.exe
```

The [release workflow](.github/workflows/release.yml) does exactly these steps on a Windows runner.

Folders only organise the files. All of them belong to one `snip` namespace, so moving a file never changes how code refers to another.

| Path | Role |
|---|---|
| `main.blood` | Entry point: `snip` opens the window, `snip --mcp` starts the server |
| `core/model.blood`, `props.blood`, `params.blood`, `choices.blood` | Project, clips, tracks, keyframes, undo history |
| `core/scene.blood` | Works out which layers are visible at a frame (shared by preview and tools) |
| `core/presets.blood` | Title styles, filters, effects |
| `core/project_io.blood` | Project files |
| `render/render.blood`, `render/ffx.blood` | Builds the ffmpeg filter graph (export and preview) and runs ffmpeg |
| `tools/tools.blood`, `tools_schema.blood`, `media_tools.blood`, `jsonw.blood`, `server.blood` | The 32 tools and the MCP server |
| `tools/live.blood` | The link between `--mcp` and an open window |
| `ui/window.blood` | The editor window |
| `tests/` | Tests for the editing core, the graph builder and the tools |
| `assets/` | Logo and screenshots |

---

## How it works

```
 you ──► window ────────┐
                        ├──► project model ──► scene (layers at a frame) ──► ffmpeg filter graph ──► preview / export
 AI  ──► snip --mcp ────┘
           └── live link: when a window is open, tool calls go to it
```

- The **project model** is plain data with an undo history. The window and the MCP server edit it through the same functions.
- The **scene** step turns the model into the layers visible at one moment. Preview and tools share it.
- The **filter graph** builder turns those layers into an ffmpeg command. Preview draws one frame this way and export draws them all.

---

## Acknowledgements

Built with [Blood](https://github.com/anomalyco/blood) and [FFmpeg](https://ffmpeg.org).
