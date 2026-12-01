Of course. Below is a standalone Markdown document containing the Transbot-specific workflow, folder structure, and all three ready-to-use GitHub Copilot prompts.

I'd save it as:

`Transbot_AI_Reverse_Engineering_Workflow.md`

Writing

# Transbot - AI-Assisted Reverse Engineering Workflow

## Sega Master System | Z80 Assembly | GitHub Copilot | C Reconstruction

**Project:** Transbot\
**Original platform:** Sega Master System\
**Original language:** Zilog Z80 Assembly\
**Disassembly:** main.asm\
**Original ROM:** Transbot.sms (32KB, if available)\
**Binary assets:** Six extracted .dat files\
**Primary AI environment:** Visual Studio Code / GitHub Copilot Chat

---

# 1\. PROJECT OBJECTIVE

The objective is to reverse engineer the original Transbot Sega Master System game using AI-assisted analysis of its Z80 assembly source and extracted binary resources.

The ultimate goal is to progressively reconstruct the original game functionality as readable, maintainable C code.

The process involves:

1. Inspecting the complete project workspace.
2. Understanding the original ROM and assembly layout.
3. Identifying Z80 routines and their purposes.
4. Reconstructing the game's main execution flow.
5. Understanding memory usage and data structures.
6. Identifying relationships between routines.
7. Investigating graphics and sound resources.
8. Reconstructing individual game subsystems in C.
9. Validating reconstructed functionality against the original game.

The original assembly and ROM remain the authoritative sources.

AI-generated explanations and C code must be verified.

---

# 2\. ORIGINAL TRANSBOT WORKSPACE

Original project:

https://github.com/SteveProXNA/Z80code/tree/main/04-Games/Transbot

The project contains:

- main.asm: Disassembled Z80 assembly source.
- Six .dat files: Extracted binary data.
- Existing assembler and development configuration files.

If available, also include:

- Transbot.sms: Original 32KB ROM.

Do not modify or overwrite the original files.

Preserve the existing assembly labels, comments, addresses and binary references.

---

# 3\. RECOMMENDED PROJECT STRUCTURE

Add two new directories to the existing Transbot project.

text

```text
Transbot/
│
├── main.asm
├── Transbot.sms
│
├── data/
│   ├── file1.dat
│   ├── file2.dat
│   ├── file3.dat
│   ├── file4.dat
│   ├── file5.dat
│   └── file6.dat
│
├── .vscode/
├── build.bat
├── build.sh
│
├── reverse_engineering/
│   ├── project_inventory.md
│   ├── memory_map.md
│   ├── routines.md
│   ├── call_graph.md
│   ├── game_state.md
│   ├── data_structures.md
│   ├── graphics_assets.md
│   ├── unknowns.md
│   └── analysis_log.md
│
└── reconstructed_code/
    ├── main.c
    ├── player.c
    ├── enemies.c
    ├── sprites.c
    ├── collision.c
    ├── sound.c
    └── game_state.c
```

The six .dat filenames should initially remain exactly as they exist in the original project.

The directory structure is a proposed organisation. Existing build files and assembly include paths must be preserved.

---

# 4\. PURPOSE OF THE DOCUMENTATION FILES

## project\_inventory.md

Records the complete workspace inventory.

Include:

- Original filenames.
- File sizes.
- File types.
- Binary file checksums.
- Assembly source references.
- .incbin references.
- ROM layout information.
- Build configuration.

## memory\_map.md

Records:

- ROM addresses.
- RAM addresses.
- Hardware registers.
- VDP ports.
- Sprite attribute table.
- Game variables.
- Bank-switching information.

## routines.md

Records each discovered Z80 routine.

Include:

- Original address.
- Assembly label.
- Inferred function name.
- Purpose.
- Input registers.
- Output registers.
- Registers modified.
- Memory locations read and written.
- Calls to other routines.
- Confidence level.

## call\_graph.md

Documents relationships between routines and the game's execution hierarchy.

## game\_state.md

Documents:

- Startup.
- Title screen.
- Main menu.
- Gameplay.
- Player states.
- Enemy states.
- Level progression.
- Game over.

## data\_structures.md

Documents:

- Player structures.
- Enemy structures.
- Sprite attributes.
- Animation sequences.
- Level data.
- Object tables.
- Collision data.

## graphics\_assets.md

Investigates the six binary files.

Record:

- File sizes.
- Binary formats.
- Tile patterns.
- Sprite patterns.
- Palette data.
- Animation data.
- Compression, if present.
- Relationships to assembly routines.
- VRAM destinations.

Do not assume the contents without evidence.

## unknowns.md

Records unresolved questions and competing hypotheses.

## analysis\_log.md

Records the chronological history of all reverse-engineering investigations.

---

# 5\. PHASE 1 - INITIAL PROJECT DISCOVERY

The first objective is to get GitHub Copilot to understand the workspace.

Do not immediately ask it to reverse engineer the complete game.

Instead, establish the project inventory and generate the documentation.

## GitHub Copilot prompt 1: Initial project discovery

Copy this into GitHub Copilot Chat.

text

```text
# TRANBOT - INITIAL PROJECT DISCOVERY

You are assisting with the reverse engineering of Transbot,
an original Sega Master System game.

The workspace contains:

- main.asm: Disassembled Z80 assembly source.
- Transbot.sms: Original 32KB ROM, if present.
- Six binary .dat files containing extracted ROM data.
- Existing assembler and development configuration files.

ULTIMATE OBJECTIVE:

Understand the original game logic and progressively
reconstruct it as readable and maintainable C code.

PHASE 1: PROJECT DISCOVERY ONLY.

Inspect the entire workspace.

1. Identify every source file.
2. Identify every binary file.
3. Record file sizes.
4. Identify all .incbin references in main.asm.
5. Establish which binary files are referenced by the assembly.
6. Record the locations and sizes of embedded data.
7. Identify the assembler dialect and existing build configuration.
8. Identify ROM origin, address ranges and available memory information.
9. Identify the Z80 entry point and interrupt vectors where possible.
10. Identify existing labels, comments and routine boundaries.

BINARY DATA:

Do not treat binary graphics files as executable Z80 code.

Investigate their contents and determine whether they appear
to contain:

- Tile patterns.
- Sprite patterns.
- Palette data.
- Tile maps.
- Animation data.
- Other game resources.

Do not assume the contents without evidence.

Where binary inspection is required, use suitable scripts
or binary-analysis tools and record the results.

IMPORTANT:

- Do not modify main.asm.
- Do not modify any original binary files.
- Do not modify Transbot.sms.
- Do not generate C code yet.
- Do not attempt to reverse engineer the entire game.

PHASE 1 OUTPUT:

Create a reverse_engineering directory.

Create these Markdown files:

1. project_inventory.md
2. memory_map.md
3. routines.md
4. call_graph.md
5. game_state.md
6. data_structures.md
7. graphics_assets.md
8. unknowns.md
9. analysis_log.md

Populate them only with information that can be established
from the available files.

Clearly distinguish confirmed information from hypotheses.

Preserve original addresses, labels and filenames.

Finally, provide a summary of the project structure and
recommend the best subsystem to investigate first.

Do not modify any original project files.
```

### Expected result

Copilot should create the documentation directory and populate the Markdown files with its initial discoveries.

Review the generated documentation.

Do not assume that every inferred routine name or memory address is correct.

---

# 6\. PHASE 2 - REVERSE ENGINEER THE MAIN GAME ARCHITECTURE

Once the initial documentation exists, begin the actual Z80 analysis.

Start with:

- Reset and startup routines.
- Hardware initialisation.
- RAM initialisation.
- VDP configuration.
- Interrupt handling.
- Main game loop.
- Game-state dispatch.
- Frame update sequence.

This provides the foundation for understanding all subsequent subsystems.

## GitHub Copilot prompt 2: Main architecture analysis

text

```text
# TRANBOT - PHASE 2: GAME ARCHITECTURE ANALYSIS

We are now beginning the actual reverse engineering of Transbot.

Consult the documentation in reverse_engineering/ before starting.

Use main.asm as the authoritative source of Z80 instructions.

TASK:

Reverse engineer the initialisation sequence and main game
execution architecture.

Investigate:

1. Reset and startup routines.
2. Hardware initialisation.
3. RAM initialisation.
4. VDP configuration.
5. Interrupt setup and interrupt handlers.
6. Main game loop.
7. Game-state dispatch.
8. Frame update sequence.
9. Calls to other major routines.

For each discovered routine:

- Record its original address.
- Record its original label.
- Explain its purpose.
- Explain its execution flow.
- Track register and flag usage.
- Identify memory locations accessed.
- Identify other routines called.
- Identify hardware interactions.

Follow calls into other routines only where necessary
to understand the architecture.

Do not attempt to fully reverse engineer every subsystem yet.

OUTPUT:

1. Produce a detailed technical explanation of the startup sequence.
2. Produce a detailed explanation of the main game loop.
3. Identify the major game subsystems.
4. Produce a preliminary call graph.
5. Identify unresolved questions.

Update the relevant files in reverse_engineering/.

Do not modify main.asm or the original binary files.

Do not generate C code at this stage.
```

### Expected result

Copilot should establish:

- How the game starts.
- How the SMS hardware is configured.
- How the main loop executes.
- How interrupts are handled.
- How different game states are processed.
- Which routines represent major game subsystems.

The documentation should be updated accordingly.

---

# 7\. PHASE 3 - C RECONSTRUCTION

Once the main architecture is understood, begin reconstructing individual subsystems in C.

Do not attempt to translate all 7,000 lines at once.

Instead, reconstruct one logical subsystem at a time.

Examples:

- Main game loop.
- Player movement.
- Enemy behaviour.
- Collision detection.
- Sprite animation.
- Level management.
- Sound.

## GitHub Copilot prompt 3: C reconstruction

text

```text
# TRANBOT - PHASE 3: C RECONSTRUCTION

We are now progressively reconstructing the original
Transbot game in C.

Consult all relevant documentation in reverse_engineering/.

Use main.asm as the authoritative source.

Use the existing reconstructed_code/ files to maintain consistency.

TASK:

Reconstruct the subsystem identified in the current
investigation as readable and maintainable C code.

Requirements:

1. Preserve the original game logic.
2. Preserve Z80 arithmetic and overflow behaviour where relevant.
3. Preserve the original state transitions.
4. Document hardware-dependent operations separately.
5. Use meaningful function and variable names.
6. Include comments identifying the original Z80 addresses.
7. Identify incomplete or uncertain functionality.
8. Do not invent missing functionality.

Where Z80 operations interact directly with Sega Master
System hardware, use clearly defined hardware abstraction functions.

Do not silently replace hardware interactions with
ordinary C logic.

OUTPUT:

- Create or update the appropriate C files in reconstructed_code/.
- Explain how the reconstructed C corresponds to the original Z80 routines.
- Identify functionality that has not yet been reconstructed.
- Update the relevant Markdown documentation.
- Record the investigation in analysis_log.md.

Do not modify main.asm or the original binary files.

Do not claim the C reconstruction is functionally equivalent
until it has been validated.
```

### Expected result

Copilot should:

1. Analyse the relevant Z80 routines.
2. Explain their functionality.
3. Generate the corresponding C code.
4. Record original assembly addresses in C comments.
5. Update the documentation.
6. Record unresolved functionality.

The original assembly must remain unchanged.

---

# 8\. PHASE 4 - GRAPHICS AND BINARY DATA INVESTIGATION

The six .dat files should be investigated as a separate subsystem.

They may contain:

- SMS tile patterns.
- Sprite patterns.
- Background graphics.
- Animation data.
- Palette information.
- Other binary resources.

Do not assume their contents.

For each file, investigate:

1. File size.
2. Binary structure.
3. Possible graphics format.
4. Whether data is compressed.
5. References from main.asm.
6. Assembly routines that access the data.
7. Destination addresses in VRAM.
8. How the data is used during gameplay.

If possible, use a binary viewer or graphics tile viewer to verify the AI's interpretations.

Copilot should update graphics\_assets.md with its findings.

Important: binary data should not be treated as ordinary Z80 instructions merely because it appears in the ROM address space.

---

# 9\. PHASE 5 - REVERSE-ENGINEERING ORDER

Suggested investigation sequence:

## Game architecture

1. Reset and initialisation.
2. Hardware configuration.
3. Main game loop.
4. Interrupt handlers.
5. Game-state management.

## Core game logic

6. Player input.
7. Player movement.
8. Player animation.
9. Enemy behaviour.
10. Collision detection.

## Graphics and sound

11. Sprite management.
12. Tile management.
13. VDP and VRAM updates.
14. Scrolling.
15. PSG sound and music.

## Game content

16. Level management.
17. Object placement.
18. Weapons and projectiles.
19. Scoring and bonuses.
20. Lives and game progression.

## Integration

21. Connect reconstructed subsystems.
22. Resolve shared memory and state dependencies.
23. Validate reconstructed behaviour.
24. Complete missing functionality.

The actual order should be adjusted according to the call graph and dependencies discovered in main.asm.

---

# 10\. EMULATOR VALIDATION

Use Emulicious or another suitable Sega Master System emulator and debugger.

Static AI analysis should be combined with runtime investigation.

Useful debugging activities include:

- Setting breakpoints on suspected routines.
- Inspecting Z80 register values.
- Watching RAM locations.
- Following the call stack.
- Observing VRAM changes.
- Checking interrupt behaviour.
- Comparing game states.
- Examining graphics updates.

The objective is to verify the AI's interpretation against actual execution.

AI helps explain what the code appears to do.

The emulator helps establish what the game actually does.

---

# 11\. COST OPTIMISATION

Avoid repeatedly submitting the complete assembly source.

Instead:

1. Investigate one subsystem at a time.
2. Refer to relevant assembly labels and addresses.
3. Follow dependencies only where necessary.
4. Consult existing Markdown documentation.
5. Avoid repeatedly including unrelated source code.
6. Use economical models for straightforward analysis.
7. Reserve stronger reasoning models for difficult investigations.

Evaluate models using identical test routines.

Measure:

- Accuracy.
- Completeness.
- Unsupported assumptions.
- Register and flag tracking.
- C reconstruction quality.
- Processing time.
- Copilot AI credit consumption.

Model availability and Copilot multipliers change over time, so check the current Copilot model selector and billing information.

---

# 12\. GIT VERSION CONTROL

Use Git to protect the original project and all generated work.

Recommended procedure:

1. Commit the original Transbot workspace.
2. Preserve main.asm and all original binary files.
3. Commit initial documentation.
4. Commit after each completed subsystem.
5. Review AI-generated C code.
6. Review documentation updates.
7. Revert incorrect AI modifications when necessary.

Example commit messages:

text

```text
Initial Transbot project inventory

Documented main game architecture

Reconstructed player movement

Identified enemy data structures

Reconstructed collision detection

Documented sprite animation system
```

---

# 13\. DAILY WORKFLOW

For each new subsystem:

1. Select the subsystem.
2. Open Copilot Chat.
3. Select an appropriate model.
4. Ask Copilot to consult reverse\_engineering/.
5. Identify relevant Z80 routines in main.asm.
6. Analyse the routines and dependencies.
7. Ask Copilot to explain execution flow.
8. Request the C reconstruction.
9. Update the Markdown documentation.
10. Review the findings against the original assembly.
11. Validate against emulator behaviour where possible.
12. Commit the completed work to Git.

Repeat for the next subsystem.

---

# 14\. FIRST PRACTICAL EXPERIMENT

Start with the main game loop.

Ask Copilot to:

1. Identify the main game loop.
2. Explain its execution sequence.
3. Identify routines called by the main loop.
4. Identify state-dependent dispatch.
5. Identify interrupt dependencies.
6. Produce a C reconstruction.
7. Update routines.md.
8. Update call\_graph.md.
9. Update game\_state.md.
10. Record unresolved questions in unknowns.md.

This provides a practical test of the methodology before tackling the more complicated player and enemy systems.

---

# 15\. IMPORTANT QUALITY CONTROL RULES

- The original assembly is authoritative.
- Do not invent routine names or memory meanings.
- Distinguish confirmed facts from hypotheses.
- Preserve original addresses.
- Preserve Z80 register and flag semantics.
- Account for alternate registers.
- Preserve hardware interactions.
- Validate C reconstructions against the original.
- Keep the documentation current.
- Never claim equivalence without testing.

---

# 16\. FINAL PROJECT OBJECTIVE

The completed project should contain:

1. A documented understanding of the original Z80 assembly.
2. A reconstructed memory map.
3. A documented call graph.
4. A documented game-state machine.
5. Identified game data structures.
6. Identified and documented binary graphics resources.
7. Readable C implementations of the game's subsystems.
8. A record of unresolved functionality.
9. A validated reconstruction process.

The overall methodology:

**DISCOVER THE WORKSPACE → DOCUMENT THE PROJECT → ANALYSE THE Z80 → UNDERSTAND THE LOGIC → RECONSTRUCT IN C → VALIDATE → MOVE TO THE NEXT SUBSYSTEM.**

---

END OF DOCUMENT

## Suggested use

Keep this document alongside your master guide:

text

```text
Documentation/
│
├── Sega_Master_System_Reverse_Engineering_Guide.md
└── Transbot_AI_Reverse_Engineering_Workflow.md
```

The first document describes the overall methodology. The second is your practical Transbot implementation plan, including the three Copilot prompts you can reuse.

My advice: Save both before starting the Transbot experiment. That gives you a reusable process you can apply to your other Sega Master System and Z80 games.