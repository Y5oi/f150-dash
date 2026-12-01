# BCM output-control codes (2017 F-150 5.0), captured 2026-12-01

Captured with the dash Scanner's Listen mode (UniCarScan) while FORScan (vLinker) drove each output in its
Control window. BCM request 0x726 / reply 0x72E. Each output is UDS IO control (2F), DID, sub 03 (short-term),
then 01 = on, 02 = off. Horn is momentary (reply 00).

| Output id | Light | On | Off |
|---|---|---|---|
| lowL | Low beam left | 2F40E70301 | 2F40E70302 |
| lowR | Low beam right | 2F40E80301 | 2F40E80302 |
| hiL | High beam left | 2F40DB0301 | 2F40DB0302 |
| hiR | High beam right | 2F40DA0301 | 2F40DA0302 |
| park | Amber stripes (PARK_LAMPS_F) | 2F41F00301 | 2F41F00302 |
| rev | Reverse lamps | 2F40C80301 | 2F40C80302 |
| tLF | Turn front left | 2F40E40301 | 2F40E40302 |
| tLR | Turn rear left | 2F40E20301 | 2F40E20302 |
| tRF | Turn front right | 2F40E30301 | 2F40E30302 |
| tRR | Turn rear right | 2F40E00301 | 2F40E00302 |
| horn | Horn | 2F41D30302 | 2F41D30301 |

## Security access required (blocker)
Before any 2F, FORScan authenticated to the BCM:
  726: 1003            → 72E: 5003003201F4   (extended session)
  726: 2703            → 72E: 67033EC31A      (seed = 3E C3 1A, level 3)
  726: 27049B6686      → 72E: 6704            (key = 9B 66 86 accepted)
  ... 2F commands ...
  726: 1001                                   (ends session, returns all outputs to the truck)
Seed is random per session, so the key must be computed from the seed (Ford algorithm, held in FORScan).
Only one seed/key pair captured; FORScan.log does not record the raw exchange. Algorithm not yet known.

## Security algorithm: not recoverable (conclusion 2026-12-01)
Collected 5 seed/key pairs by sniffing FORScan's handshake:
  343DEB->32DC57, 55C58D->633612, 2576A7->EC6F8A, 4CEABD->A81F67, 3EC31A->9B6686
Tested affine (a*s+b mod 2^24), XOR-const, add-const, multiply, all bit-rotations, rotation-XOR
combinations, byte permutations, and per-byte affine. None fit. The map mixes bytes nonlinearly.
This is Ford's licensed security algorithm (held inside FORScan); it cannot be derived from I/O pairs.
=> The dash cannot authenticate to the BCM, so it cannot send the 2F light commands over CAN.
The captured light codes above are correct but unusable without the key.
For autonomous light effects, drive the light circuits with relays (ESP32 GPIO -> automotive relays),
which bypasses the BCM and its security entirely.
