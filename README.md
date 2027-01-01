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
- [The 31 AI tools](#the-31-ai-tools)
- [Export](#export)
- [Build from source](#build-from-source)
- [How it works](#how-it-works)
- [Known limitations](#known-limitations)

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
| **Add to timeline** (top left) | Title, Colour, Gradient and Adjustment layer. An adjustment layer applies its colour settings and effects to everything below it. |
| **Media** (left) | Type or paste a path and press *Import file*, or copy files in Explorer and press **Ctrl+V**. Video, pictures, sound and `.srt` subtitles are supported. |
| **Preview** (centre) | The real picture, drawn by ffmpeg a moment after you stop moving. While the timeline plays it falls back to a simple block preview. |
| **Inspector** (right) | Tabs for *Move*, *Light*, *Colour*, *FX*, *Key* (green screen and masks) and *Sound*. Every number has `-` and `+` steps and a reset button. |
| **Transport** | Previous and next frame, Play, Split, Move, Trim in and out, Delete, and timeline zoom. |
| **Timeline** | Video tracks (V1, V2, ...) and sound tracks (A1, A2, ...). Each track can be hidden, muted or locked. Tracks higher in the list cover the ones below. |

**Mouse**

- Drag a clip to move it.
- Drag the left or right end of a clip to trim it.
- Clip edges and the playhead snap to each other.

**Keyboard**

| Key | Action |
|---|---|
| `Space` | Play / pause (plays the timeline's sound through `ffplay`) |
| `Left` / `Right` | Step one frame |
| `S` | Split at the playhead |
| `Delete` | Remove the selected clip |
| `Ctrl+Z` / `Ctrl+Y` | Undo / redo |
| `Ctrl+V` | Import files you copied in Explorer |

---

## Editing with an AI

Snip includes an MCP server. Add it to Claude Code with one command:

```sh
claude mcp add --scope user snip -- C:\path\to\snip.exe --mcp
```

Any other MCP client works the same way: start `snip.exe --mcp` as a stdio server.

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

## The 31 AI tools

| Group | Tools |
|---|---|
| **Read** | `get_project`, `list_options`, `get_status` |
| **Media** | `import_media`, `remove_silence`, `mark_beats`, `detect_scenes`, `reverse_clip` |
| **Build the timeline** | `add_clip`, `add_title`, `add_captions`, `add_shape`, `update_track` |
| **Change clips** | `update_clips`, `trim_clip`, `split_clips`, `delete_clips`, `set_keyframes`, `speed_curve`, `apply_look`, `set_transition` |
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
| `tools/tools.blood`, `tools_schema.blood`, `media_tools.blood`, `jsonw.blood`, `server.blood` | The 31 tools and the MCP server |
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

## Known limitations

Snip is young. Please read this before you rely on it.

**Verified**

- Export: every filter, effect, transition, blend mode, mask and title animation was exported on its own, and 12 random combinations plus one project using most features at once were exported and checked. A blend mode on a rotated clip, a GIF export with sound, and `get_status` reporting the wrong state were found this way and fixed. Each output was checked by ffprobe for length and streams, but not inspected frame by frame. A project with many effects is slow: the large test project took about 90 seconds to export 6 seconds of video.
- `mark_beats`, `detect_scenes`, `remove_silence` and `reverse_clip` gave correct results on generated test media (known beats, colour cuts, a silent gap, a reversed colour sequence). Real footage is untested. A beat at exactly 0 seconds is found, and a steady tone gets no markers.
- The sound pipeline behind Space produces audio (its level was measured) and plays through `ffplay` without errors.

**Not verified**

- I could not hear the sound on Space, so playback on a real speaker is unconfirmed.
- The 8 render tests in `tests/render_tests.blood` have not been run: `blood test` crashed the compiler with an out-of-memory error. The build passes. The other 29 tests were not confirmed in this run either.
- Nothing tests the window.
- `Ctrl+V` import: the clipboard command was tested with normal paths, paths with spaces, non-English file names and an empty clipboard. Pressing Ctrl+V inside the window was not tested, and files copied from places other than Explorer were not tried.

**Export does not always match the preview**

- Transitions come out as fades, slides or zooms close to the named style.
- Blend modes use the clip's middle position, and animated opacity is averaged.
- Wave, halftone and kaleidoscope are approximations.
- Text gradients and letter spacing are ignored.

**Missing**

- No drag-and-drop from Explorer (the UI toolkit has no drop event). Copy the files and press `Ctrl+V`.
- No keyframe editing controls in the window. Keyframes are set through the AI tools. Numbers change with `-` and `+` steps and cannot be typed or scrubbed.
- Windows only. The code that starts ffmpeg uses PowerShell and `taskkill`.
- Needs `ffmpeg` and `ffprobe` on `PATH`.

---

## Acknowledgements

Built with [Blood](https://github.com/anomalyco/blood) and [FFmpeg](https://ffmpeg.org).
