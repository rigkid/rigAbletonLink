# rigAbletonLink

![preview](examples/link/img/preview.gif)

Optional **Ableton Link** fulfillment for RigKit. Leaf pack - nothing in the host depends on it.

Each Update polls Link and writes:

| POD | Fields |
|-----|--------|
| `CMusicClock` (`rig.music.clock`) when `externalSync` | `syncBeat`, `syncPhase` (0-1), `phaseTicks` |
| `CMusicTransport` (`rig.music.transport`) | `bpm`, `positionBeats`; `playing` when start/stop sync is on |

No Contract schema is named after Ableton - product protocols stay in packs ([clock.md](../../docs/contract/RigWorks/schemas/music/clock.md)).

## License

**GPLv2-or-later** (Ableton Link SDK). Linking this pack into an app obligates that **app** under the GPL unless you have Ableton's commercial Link license. Core RigKit stays MIT. See [LICENSE](LICENSE).

## Style

Format first-party `src/` and `examples/` with clang-format before commit (never `third_party/`).

```bash
./tools/format.sh
./tools/install-hooks.sh    # once per clone - pre-commit formats staged C/C++
```

Hooks only look for `clang-format` on PATH and warn, without formatting, when it is missing. Put it on PATH:

- **Windows:** install [LLVM](https://github.com/llvm/llvm-project/releases) (enable "Add LLVM to the system PATH"), or `winget install LLVM.LLVM`, then open a new shell. Confirm: `clang-format --version`.
- **macOS:** `brew install clang-format`
- **Linux:** `sudo apt install clang-format`

From a RigKit host checkout, `./tools/install-hooks.sh` wires every pack repo. Full policy: [RigKit packs Style](https://github.com/rigkid/RigKit/blob/main/packs/README.md#style).
