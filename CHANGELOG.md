## Updates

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
