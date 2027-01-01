# Snip

A compact video editor written in [Blood](../../README.md).

- **Editor window** (`snip`): library, live preview, inspector, transport and a multi-track timeline on the GPU UI toolkit. About 150 MB resident, most of it the window/GPU baseline.
- **AI tools** (`snip --mcp`): the same edit functions served over MCP on stdio, so an assistant can build and edit a project.

## Layout

| File | Role |
|---|---|
| `model.blood`, `props.blood`, `params.blood`, `choices.blood` | Project, clips, tracks, keyframes, undo history |
| `scene.blood` | Builds the layers visible at a frame (shared by preview and tools) |
| `presets.blood` | Title styles, filters, effects |
| `tools*.blood`, `media_tools.blood`, `jsonw.blood`, `server.blood` | The 31 tools and the MCP server |
| `render.blood`, `ffx.blood` | Filter-graph builder (export and preview) and ffmpeg helpers |
| `window.blood` | The editor window |
| `assets/logo.png` | Logo |

## Use

    blood build . -o snip.exe
    snip.exe          # editor
    snip.exe --mcp    # MCP server

Shortcuts: Space play/pause, Left/Right step a frame, S split, Delete remove, Ctrl+Z / Ctrl+Y undo / redo.

Needs `ffmpeg` and `ffprobe` on PATH for probing, preview frames, export, silence removal, beat and scene detection and reversing (they run as child processes, so Snip itself stays small).

Live link: while the window is open (and the mouse has moved over it once), `snip --mcp` sends every tool call to the window, so an AI edits the project you are looking at. Space plays the timeline sound through ffplay.

Editing: drag a clip to move it, drag its left or right end to trim it (edges and the playhead snap). Ctrl+V imports files copied in Explorer. The preview shows the real picture, drawn by ffmpeg a moment after you stop.

Not included: dropping files from Explorer onto the window (the UI toolkit has no drop event yet; copy the files and press Ctrl+V instead).
