# Local fixes to the upstream sources

`src/` is pristine upstream PyCPL/PyHDRL. The patches here are applied to it by
`setup.py` before every build, so the wheels we publish differ from ESO's by
exactly this directory.

## What qualifies

Every patch makes our wheel behave differently from ESO's under the same version
number, so the bar is high. Two directions of divergence, only one acceptable:

* **Code that works on ESO's build must keep working on ours.** A patch that
  changes the result of a call which currently *succeeds* is out, however wrong
  that result looks. Those belong upstream, and only upstream.
* **Code that works on ours may fail on ESO's.** Unavoidable for any fix, and
  acceptable when the current behaviour is an outright error or undefined
  behaviour, and when the patched behaviour is what upstream clearly intends and
  will eventually ship.

Every patch must have a ticket filed with ESO first; the reproducer lives in
`eso-bugs/`. The patch is a stopgap, not a fork.

## Current patches

| patch | fixes | reproducer |
|---|---|---|
| `0004-cplcore-polynomial-fit-sampsym-buffer.patch` | `Polynomial.fit` releases a `new cpl_boolean[]` array with plain `delete` (undefined behaviour), and leaks it on the three throw paths in between. | `eso-bugs/8_cpl_polynomial_fit_leak.py` |
| `0005-cplcore-vector-wrap-allocator.patch` | `Vector(sequence)` hands a `new double[]` buffer to `cpl_vector_wrap`, but `~Vector` calls `cpl_vector_delete`, which releases it with `cpl_free()`. Mismatched allocator, and a leak whenever the wrap fails. | `eso-bugs/9_cpl_vector_wrap_allocator.md` |
| `0006-cpldrs-detector-noise-ring-buffer.patch` | `get_noise_ring` leaks its `new double[4]` whenever the CPL call fails, since the `delete[]` follows the throwing call. | `eso-bugs/7_...` (noted in the same report) |

These three change no observable behaviour at all — they remove undefined
behaviour and leaks — so they sit outside the split above and carry no
divergence risk. PyCPL 1.0.5 / PyHDRL 1.0.1 fixed the other six we carried
(0001–0003, 0007–0009) upstream; they were deleted on that upgrade. ESO solved
0007 differently: `hdrl.core.Image` is indexed `img[y][x]`, not `img[y, x]`.

## When a patch collides with an upstream test

`tests/` and `tests-hdrl/` are ESO's own suites, pristine like `src/`, and CI runs
both against every wheel. A patch that changes observable behaviour can therefore
make an upstream test fail — and when it does, **the test change belongs in the same
patch file**, not in a separate commit to the test tree. `apply.py` runs `patch -p1`
from the repo root, so a patch may touch any path; keeping the two together means the
pristine tree stays pristine, `--revert` restores both halves, and a `stale` report on
the next upgrade covers the test as well as the code.

Which way to change the test needs a moment's thought, because the two divergence
directions above apply to it too:

* The test asserts the buggy behaviour outright (it pins an exception we no longer
  raise, say). Update the assertion, and say in the patch header that ESO's ticket
  should update it the same way. This is the normal case.
* The test fails for a reason the patch did not intend. That is the patch being wrong,
  not the test. Fix the patch.

Never delete or `skip` an upstream test to make a patch apply cleanly: a skipped test
is a divergence nobody can see. As of PyHDRL 1.0.1 / PyCPL 1.0.5 no patch needs this —
all 1196 + 346 tests pass with the three patches applied.

## Working with them

```bash
python patches/apply.py --check     # status of each patch, changes nothing
python patches/apply.py --apply     # what setup.py runs; idempotent
python patches/apply.py --revert    # restore pristine src/
```

`git checkout -- src/` does the same as `--revert`, more bluntly.

## On an upstream release

Revert first, drop in the new upstream `src/`, re-apply the four `bind_*` renames
(see `CLAUDE.md`), then run `--check`. A patch reporting `stale` means ESO
touched that code — most likely they fixed it, which is the point of having
filed the ticket. Read their version, then rebase the patch or delete it.

Never force or fuzz a patch that does not apply cleanly. A half-applied patch
ships silently different behaviour under a version number that promises
otherwise, which is the one failure mode this directory exists to avoid.
