Absolutely. I'll consolidate the discussion into a master project guide that you can save locally and use as your reference throughout the Sega Master System reverse-engineering project.

I'll include the folder structure, complete Copilot prompts, recommended workflow, documentation strategy, C reconstruction process, model selection and cost-saving recommendations.

One correction to our earlier discussion: model names and Copilot credit multipliers change over time, so I'll make the model recommendations workflow-based rather than treating previously mentioned prices as guaranteed current rates.

# Sega Master System Reverse Engineering Guide

Writing

# Sega Master System Reverse Engineering Guide

## Using GitHub Copilot, Claude, Codex and AI-assisted Z80 analysis

**Project objective:** Reverse engineer an original Sega Master System game written in pure Z80 assembly and progressively reconstruct its functionality as readable, maintainable C code.

**Original source:** `code.s` (approximately 7,000 lines)

**Primary development environment:** Visual Studio Code with GitHub Copilot Chat.

---

# 1\. PROJECT OVERVIEW

The objective is to use AI-assisted reverse engineering to understand an existing Sega Master System game written in Z80 assembly.

The process involves:

1. Analysing the original Z80 assembly.
2. Identifying routines and their purposes.
3. Reconstructing the game's execution flow.
4. Understanding memory usage and data structures.
5. Identifying relationships between routines.
6. Reconstructing individual game subsystems.
7. Translating the discovered functionality into C.
8. Maintaining permanent documentation of all discoveries.

The original Z80 assembly remains the authoritative source.

AI-generated explanations and C code must be checked against the original assembly.

The project should be conducted incrementally, subsystem by subsystem, rather than asking an AI model to understand the entire game in one operation.

# 2\. PROJECT DIRECTORY STRUCTURE

Create the following directory structure:

text

```text
YourGame/
│
├── code.s
│
├── reverse_engineering/
│   ├── memory_map.md
│   ├── routines.md
│   ├── call_graph.md
│   ├── game_state.md
│   ├── data_structures.md
│   ├── unknowns.md
│   └── analysis_log.md
│
└── reconstructed_code/
    ├── main_loop.c
    ├── player.c
    ├── enemies.c
    ├── sprites.c
    ├── collision.c
    ├── sound.c
    └── game_state.c
```

The directories have different purposes.

## 2.1 reverse\_engineering/

This directory contains the accumulated knowledge of the original game.

### memory\_map.md

Records known memory locations.

Examples:

- RAM addresses.
- ROM addresses.
- Hardware registers.
- VDP ports.
- Sprite attribute table locations.
- Player coordinates.
- Enemy data.
- Game-state variables.
- Bank-switching information.

Record the original address, size, purpose and confidence level wherever possible.

### routines.md

Records discovered Z80 routines.

For each routine, record:

- Original address.
- Original assembly label.
- Inferred function name.
- Purpose.
- Input registers.
- Output registers.
- Registers modified.
- Memory locations read.
- Memory locations modified.
- Other routines called.
- Confidence level.

### call\_graph.md

Records relationships between routines.

For example:

text

```text
MAIN_LOOP
    |
    +-- UPDATE_GAME
    |       |
    |       +-- UPDATE_PLAYER
    |       +-- UPDATE_ENEMIES
    |       +-- CHECK_COLLISIONS
    |
    +-- UPDATE_SPRITES
    |
    +-- PLAY_SOUND
```

This should progressively reflect the actual relationships discovered in the assembly.

### game\_state.md

Documents the game's state machine.

Examples:

- Initialisation.
- Title screen.
- Main menu.
- Gameplay.
- Player movement.
- Enemy encounters.
- Pause.
- Level completion.
- Game over.

Record the conditions that cause transitions between states.

### data\_structures.md

Documents discovered structures.

Examples:

- Player structure.
- Enemy structure.
- Sprite attributes.
- Animation sequences.
- Level data.
- Object tables.
- Collision data.
- Weapon and projectile information.

Record field offsets and sizes when established.

### unknowns.md

Contains unresolved questions and competing hypotheses.

Examples:

- Unknown memory address purpose.
- Unidentified routine.
- Unclear animation sequence.
- Unknown enemy behaviour.
- Uncertain collision algorithm.
- Unidentified hardware interaction.

Never silently convert an assumption into an established fact.

### analysis\_log.md

Provides a chronological record of investigations.

For each investigation, record:

- Date.
- Subsystem investigated.
- Z80 routines examined.
- Findings.
- Files updated.
- Outstanding questions.
- Validation status.

This makes it easier to resume work after changing AI models or starting a new conversation.

## 2.2 reconstructed\_code/

This directory contains the C-language reconstruction.

The C files should represent the original game's functionality in a readable form.

Examples:

- `main_loop.c`: Main game execution loop.
- `player.c`: Player input and movement.
- `enemies.c`: Enemy logic and behaviour.
- `sprites.c`: Sprite management and animation.
- `collision.c`: Collision detection.
- `sound.c`: Sound effects and music.
- `game_state.c`: Game-state management.

These are initial organisational suggestions. The actual division should follow the architecture discovered in the assembly.

# 3\. INITIAL GITHUB COPILOT CONFIGURATION

Open the game project in Visual Studio Code.

Open GitHub Copilot Chat.

For operations that need to create and modify workspace files, use Agent mode or another mode with workspace-editing capabilities.

Ask mode can be used for explanations and analysis, but may not directly create files.

The original assembly file must be treated as read-only.

# 4\. INITIAL COPILOT INSTRUCTION

Copy the following prompt into GitHub Copilot Chat.

## Initial project setup prompt

I am reverse engineering a Sega Master System game written entirely in Z80 assembly.

The main source file is code.s (approximately 7,000 lines).

ULTIMATE OBJECTIVE:

I want to understand the original game logic and progressively reconstruct it as equivalent, readable and maintainable C code.

For now, establish a persistent reverse-engineering knowledge base.

Create a directory called reverse\_engineering containing:

1. memory\_map.md
2. routines.md
3. call\_graph.md
4. game\_state.md
5. data\_structures.md
6. unknowns.md
7. analysis\_log.md

Inspect code.s sufficiently to establish its overall structure, identify routines, entry points, memory references and hardware interactions.

Do NOT attempt to reverse engineer the entire game in one operation.

Do NOT generate the C reconstruction yet.

IMPORTANT:

- Do not modify code.s.
- Do not invent meanings for addresses or routines.
- Distinguish confirmed facts from hypotheses.
- Record original Z80 addresses and assembly labels.
- Record dependencies between routines.
- Identify suitable groups of routines for subsequent C reconstruction.

These documents will be the persistent knowledge base for the entire project.

Once the initial inspection is complete, summarise what has been discovered and identify the most useful next subsystem to investigate.

# 5\. THE ACTUAL REVERSE-ENGINEERING PROCESS

This is the most important part of the methodology.

The Markdown files are NOT the reverse engineering themselves.

They are the accumulated knowledge produced by the reverse engineering process.

The process is:

1. Copilot reads and analyses relevant portions of code.s.
2. Copilot explains the Z80 execution flow.
3. Copilot identifies the functionality of the routines.
4. Copilot reconstructs the discovered functionality as C.
5. Copilot updates the Markdown documentation.
6. The next investigation uses the accumulated knowledge.

This creates a continuous cycle of analysis, reconstruction and documentation.

## 5.1 Example: Reverse engineering player movement

Suppose Copilot identifies a player movement routine at address $6500.

The objective is to discover:

- How player input is read.
- How directional controls are processed.
- How player coordinates are updated.
- How movement speed is applied.
- How movement restrictions are handled.
- How player animation changes in response to movement.

The next prompt should be:

## Player movement investigation prompt

We are now beginning the actual Z80 reverse-engineering process.

TASK: Reverse engineer the player movement subsystem.

Use code.s as the authoritative source.

First, consult the existing documentation in reverse\_engineering/.

Identify the routines responsible for:

- Reading player input.
- Processing directional controls.
- Updating player coordinates.
- Applying movement speed.
- Handling movement restrictions.
- Updating player animation in response to movement.

Analyse the relevant Z80 assembly routines in detail.

For each routine:

1. Identify its original address and label.
2. Explain its purpose.
3. Explain its execution flow.
4. Track relevant registers and flags.
5. Identify memory locations read and modified.
6. Explain calls to other routines.
7. Identify relationships with other game systems.

THEN:

Produce a faithful C-language reconstruction of the discovered player movement logic.

Create or update appropriate files in reconstructed\_code/.

C RECONSTRUCTION REQUIREMENTS:

- Preserve the original game logic.
- Use meaningful variable and function names.
- Preserve Z80 integer behaviour where relevant.
- Do not invent missing functionality.
- Document hardware-dependent operations separately.
- Include comments referencing the original Z80 addresses.
- Clearly identify any uncertain or incomplete behaviour.

Finally, update all relevant files in reverse\_engineering/.

Do not modify code.s.

The result should include:

1. A detailed explanation of the original Z80 routines.
2. The C reconstruction.
3. A list of unresolved questions.
4. The Markdown documentation updates.

# 6\. HOW THE MARKDOWN FILES CONNECT TO THE C RECONSTRUCTION

The connection is extremely important.

The original assembly is the source of truth.

The Markdown files are the persistent knowledge base.

The C files are the reconstructed implementation.

For example:

text

```text
                  code.s
                    |
                    |
              Copilot analysis
                    |
                    |
          +---------+---------+
          |                   |
          v                   v
   reverse_engineering/  reconstructed_code/
          |                   |
          |                   |
   Persistent knowledge   C implementation
          |                   |
          +---------+---------+
                    |
                    v
             Next investigation
```

Copilot must always consult the original assembly when establishing functionality.

It uses the Markdown files to avoid repeating previous discoveries and to understand relationships between subsystems.

It uses the existing C files to maintain consistency with earlier reconstruction work.

The Markdown documentation does not replace the original assembly.

# 7\. UPDATING THE DOCUMENTATION AFTER EACH INVESTIGATION

After Copilot has completed an investigation, give it this instruction:

Update the reverse-engineering documentation based on the analysis we have just completed.

Update whichever files are relevant:

- routines.md
- call\_graph.md
- game\_state.md
- data\_structures.md
- memory\_map.md
- unknowns.md
- analysis\_log.md

Preserve existing information.

Do not remove previously established findings unless there is evidence they are incorrect.

Record the source addresses and distinguish confirmed findings from hypotheses.

Where appropriate, record which C files contain the corresponding reconstructed functionality.

Do not modify code.s.

Review the changes and report which files were updated.

# 8\. INVESTIGATING THE NEXT SUBSYSTEM

Once player movement has been reconstructed, move to the next subsystem.

For example, enemy behaviour.

Use the following prompt:

Next task: Reverse engineer the enemy behaviour subsystem.

Before starting, consult all relevant documentation in reverse\_engineering/.

Reuse previously established knowledge about player coordinates, sprite structures, collision detection and game-state management.

Analyse the relevant Z80 routines in code.s.

Reconstruct the enemy behaviour in C, creating or updating the appropriate files in reconstructed\_code/.

Preserve the original game logic and reference the original Z80 addresses.

Update the reverse-engineering documentation with all new discoveries.

Do not modify code.s.

The same methodology can be applied to every subsystem.

# 9\. RECOMMENDED REVERSE-ENGINEERING ORDER

For a Sega Master System game, the following is a useful starting sequence.

## Phase 1: Game architecture

1. Initialisation.
2. Hardware setup.
3. Main game loop.
4. Interrupt handling.
5. Memory and bank management.

## Phase 2: Core game mechanics

6. Player input.
7. Player movement.
8. Player animation.
9. Enemy behaviour.
10. Collision detection.

## Phase 3: Graphics and sound

11. Sprite management.
12. Tile management.
13. VDP and VRAM updates.
14. Scrolling.
15. PSG sound and music.

## Phase 4: Game content

16. Level management.
17. Object placement.
18. Weapons and projectiles.
19. Scoring and bonuses.
20. Lives and game progression.

## Phase 5: Integration

21. Connect the reconstructed subsystems.
22. Resolve shared memory and state dependencies.
23. Validate reconstructed behaviour.
24. Complete missing functionality.

This is a suggested order, not a requirement. The actual dependency graph should determine the best sequence.

# 10\. SEGA MASTER SYSTEM HARDWARE CONSIDERATIONS

The Sega Master System is not simply a generic Z80 computer.

The reconstruction must account for the hardware environment.

Important areas include:

## Z80 processor

Pay particular attention to:

- Main registers AF, BC, DE and HL.
- Alternate registers AF', BC', DE' and HL'.
- IX and IY.
- Stack operations.
- Flag dependencies.
- Conditional branches.
- Interrupt modes.
- Signed and unsigned arithmetic.
- 8-bit and 16-bit overflow behaviour.
- Undocumented Z80 instructions, if present.

## Video Display Processor

Investigate:

- VDP control port.
- VDP data port.
- VRAM access.
- Name tables.
- Pattern tables.
- Sprite attribute tables.
- Tile and sprite updates.
- Scroll registers.
- Display modes.

## Interrupts and timing

Investigate:

- VBlank handling.
- Frame timing.
- Interrupt handlers.
- Synchronisation with graphics updates.
- Timing-dependent game logic.

## Sound

Investigate:

- SN76489 PSG operations.
- Sound effects.
- Music sequencing.
- Sound data structures.
- Sound update routines.

## Memory and banking

Investigate:

- ROM bank switching.
- RAM usage.
- Memory-mapped hardware.
- Shared variables.
- Bank-dependent routine addresses.

Hardware-dependent operations should be isolated in the C reconstruction rather than translated as ordinary game logic.

# 11\. C RECONSTRUCTION GUIDELINES

The objective is to produce readable C while preserving the original functionality.

Do not simply translate every Z80 instruction mechanically.

Instead:

1. Understand the purpose of the complete routine.
2. Identify its inputs and outputs.
3. Identify the state it modifies.
4. Understand its interactions with other routines.
5. Reconstruct its algorithm in C.
6. Preserve the original arithmetic and branching behaviour.
7. Retain comments referencing original assembly addresses.

For example, a Z80 routine might update a player's horizontal coordinate.

The C reconstruction might eventually resemble:

c

```c
void update_player_position(void)
{
    // Original Z80 routine: $6500

    if (player_moving_left)
    {
        player_x -= player_speed;
    }

    if (player_moving_right)
    {
        player_x += player_speed;
    }
}
```

This is only an illustrative example, not a translation of the actual game.

The real reconstruction must preserve the original logic, including boundaries, arithmetic wraparound, timing and side effects.

## Hardware abstraction

Some Z80 operations cannot be translated into ordinary portable C.

For example:

- Writing to VDP ports.
- Updating VRAM.
- Changing ROM banks.
- Sending PSG commands.
- Managing interrupts.

These should be represented through suitable hardware abstraction functions.

The correct abstraction depends on whether the ultimate target is a PC-based recreation or an SMS-compatible executable.

# 12\. MODEL SELECTION AND COST OPTIMISATION

The aim is to use expensive reasoning models only when necessary.

A practical model allocation is:

## Economy model

Use for:

- Routine identification.
- Simple Z80 instruction explanations.
- Register tracking.
- Address cross-referencing.
- Documentation updates.
- Straightforward C translations.

## Mid-tier reasoning model

Use for:

- Complex routine analysis.
- Control-flow reconstruction.
- Multi-routine dependencies.
- Player and enemy logic.
- Collision algorithms.
- State-machine reconstruction.

## High-end reasoning model

Use for:

- Difficult game-logic investigations.
- Complicated interrupt interactions.
- Conflicting interpretations.
- Cross-subsystem dependencies.
- Final verification of particularly difficult reconstructions.

Test candidate models on the same representative Z80 routines.

Compare:

- Accuracy.
- Completeness.
- Unsupported assumptions.
- Register and flag tracking.
- C reconstruction quality.
- Total processing time.
- Copilot AI credit consumption.

Do not assume the most expensive model produces the best value.

GitHub Copilot's available models, multipliers and billing rules change over time. Check the current model selector and GitHub billing documentation before deciding on a permanent model allocation.

# 13\. IMPORTANT COPILOT CHAT COST-SAVING STRATEGIES

For a 7,000-line assembly file, avoid repeatedly asking Copilot to analyse the entire file.

Instead:

1. Investigate one subsystem at a time.
2. Refer to the relevant assembly labels and addresses.
3. Ask Copilot to follow dependencies where necessary.
4. Consult the existing Markdown documentation.
5. Avoid repeatedly pasting large amounts of previously analysed code.
6. Keep investigations focused.
7. Update the documentation after each completed task.
8. Start fresh conversations when appropriate, using the knowledge base as context.

A useful investigation should contain enough assembly context to establish correct behaviour, but not unrelated sections of the source file.

Do not impose arbitrary line limits. A complicated routine may need substantial surrounding context.

# 14\. GIT VERSION CONTROL

Use Git to protect both the original source and the AI-generated work.

Recommended workflow:

1. Commit the original project before beginning.
2. Keep code.s unchanged.
3. Commit after each successfully completed subsystem.
4. Review AI-generated Markdown changes.
5. Review reconstructed C changes.
6. Revert incorrect AI modifications when necessary.

Example commit messages:

text

```text
Initial reverse engineering structure

Documented main game loop

Reconstructed player movement

Identified enemy data structures

Reconstructed collision detection

Documented sprite animation system
```

The Git history becomes a record of the project's progress.

# 15\. THE DAILY WORKFLOW

For each new subsystem:

1. Select the subsystem to investigate.
2. Open Copilot Chat.
3. Select an appropriate model.
4. Ask Copilot to consult the existing Markdown documentation.
5. Identify the relevant Z80 routines in code.s.
6. Analyse the routines and their dependencies.
7. Ask Copilot to explain the execution flow.
8. Ask Copilot to reconstruct the functionality in C.
9. Ask Copilot to update the relevant Markdown files.
10. Review the findings against the original assembly.
11. Validate the reconstructed C where possible.
12. Commit the completed work to Git.

Then repeat for the next subsystem.

# 16\. FIRST PRACTICAL EXPERIMENT

Do not start by reconstructing all 7,000 lines.

Begin with the main game loop.

Ask Copilot to:

1. Identify the main game loop.
2. Explain its execution sequence.
3. Identify routines called by the main loop.
4. Identify any state-dependent dispatch.
5. Identify interrupt dependencies.
6. Produce a C reconstruction.
7. Update routines.md.
8. Update call\_graph.md.
9. Update game\_state.md.
10. Record unresolved questions in unknowns.md.

This provides a practical test of the methodology.

Once successful, move on to player movement, enemy behaviour and the remaining subsystems.

# 17\. IMPORTANT QUALITY CONTROL RULES

Throughout the project, enforce the following rules.

**Original assembly is authoritative.**

Never accept an AI interpretation that cannot be supported by the original Z80 instructions or other reliable evidence.

**Separate facts from hypotheses.**

Use labels such as:

- CONFIRMED
- LIKELY
- HYPOTHESIS
- UNKNOWN

**Preserve original addresses.**

Every reconstructed C function should reference the original Z80 address or addresses wherever possible.

**Preserve Z80 behaviour.**

Be careful with flags, arithmetic overflow, signedness, register dependencies and alternate register sets.

**Do not invent hardware behaviour.**

Hardware interactions must be grounded in the actual instructions and platform documentation.

**Validate the C reconstruction.**

Where possible, compare the reconstructed implementation against emulator behaviour, test cases or execution traces.

**Maintain the documentation.**

Every completed investigation should leave the project in a better-documented state.

# 18\. FINAL PROJECT OBJECTIVE

The intended end result is:

1. A thoroughly documented understanding of the original Z80 assembly.
2. A reconstructed memory map.
3. A documented call graph.
4. A documented game-state machine.
5. Identified game data structures.
6. A collection of readable C implementations.
7. A record of unresolved functionality.
8. A reproducible and validated reverse-engineering process.

The Markdown documentation provides persistent knowledge across AI conversations and model changes.

The reconstructed C files provide the actual implementation of the discovered game functionality.

The original code.s remains the reference against which all interpretations and reconstructions are checked.

---

**END OF GUIDE**

Project principle:

ANALYSE THE Z80 → UNDERSTAND THE LOGIC → RECONSTRUCT IN C → DOCUMENT THE DISCOVERY → VALIDATE → MOVE TO THE NEXT SUBSYSTEM.

## What to do with it now

1. Copy the complete guide above.
2. Save it locally as `Sega_Master_System_Reverse_Engineering_Guide.md`.
3. Put it somewhere safe, ideally in your project documentation folder.
4. Keep a backup outside the game repository too.

One final thought: I would use this guide as the master specification for the project, rather than pasting the whole guide into Copilot every time. Copilot should receive only the relevant instructions for the current task.

That way, the guide remains your permanent reference, while individual Copilot conversations stay focused and economical.