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
