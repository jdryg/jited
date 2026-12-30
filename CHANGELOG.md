## Updates

### 2026-12-30
- app: Externally modified files message box is shown when the document's tab is opened.
- app: Fixed Find in Files crash with no opened folder.
- app: The window is opened maximized (sokol_app patch)
- app: Closing the app with unsaved documents asks the user to decide what to do.
- app: Up/Down arrows work in document switcher (Ctrl+Tab held)
- app: Added support for (Shift +) Tab focus on (prev) next input box.
- app: Moved clangd initialization into a task (improves cold start time-to-first-frame).
- app: Defer loading opened documents at startup until their tab is opened for the first time (improves cold start time-to-first-frame).
- text_editor: Fixed bug where moving past the end of the last row wrapped to the start of the last row.
- text_editor: Fixed diagnostic tooltip text alignment.
- text_editor: Fixed stale hover highlight when editing.
- jitcc: Fixed relative include paths with `..` segments.
- jitcc: Added support for volatile load/store.
- jitcc: Added basic atomic intrinsics (xchg, xadd and cmpxchg)/
- jitcc: Various bug fixes and codegen improvements.
- runtime: intrin.h

### 2026-11-28
- app: UI style JSON
- app: Added menu items for all available shortcuts (+ more)
- disassembly: The disassembly view is now a closable window
- disassembly: Disassemble data blocks (global variables)
- disassembly: Filter symbols

### 2026-11-18
- project.json: runtime.console_mode to open console for stdout/stderr output.
- app/runtime: Expand environment variables in include folder and libraries.
- app: Fixed bug when renaming a folder (its children paths weren't renamed correctly).
- debugger: Hover over expression shows current value.
- debugger: Support for global variables in the expression evaluator.
- app: Cursor history (Alt + Left/Right)
- disassembly: Go To Address/Symbol (Ctrl + LMB click)
- disassembly: Separate basic blocks with an empty line

### 2026-11-11

- text_editor: Double-click to select word, triple-click to select line.
- text_editor: Go To Line dialog (Ctrl + G).
- text_editor: LSP textDocument/hover.
- text_editor: Limit search results to 20k.
- lsp: Moved clangd log file to user data folder.
- app: Find in files.
- app: Asynchronous project folder opening.

### 2026-10-28

Initial release
