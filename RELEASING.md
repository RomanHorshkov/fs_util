# Releasing fs_util

The rules are **RELEASE-1**, the release base of HQ's bases: its words are in the HQ bases design until kyr-build carries the base as
a rules file (as it carries `share/code_style/CODE-1.json` for CODE). This page does not repeat them; it says only what is fs_util's
own. The two lanes a release can take, and which one other repositories need, are in the platform's `docs/TEST_AND_DEMO.md` §2 (the
kyr repository).

## What is fs_util's own

| | |
|---|---|
| Version | `VERSION` (1.3.1 today). A version is its own commit: `VERSION` and the README's `History:` line. |
| Pipeline | `./utils/run_pipeline.sh` from the repository's root: the pinned kyr-build's (3.2.0) `share/pipeline.sh`, GREEN only when no stage failed; its stage `reproducible` (`utils/check_reproducible.sh`) builds the debs again in a fresh clone of the commit and wants the same `SHA256SUMS`. |
| Release build | `./utils/deps.sh sysroot`, then `build/sysroot/share/kyr-build/build_root.sh enter --offline -- ./utils/build_deb.sh`, in two clean clones of the commit; `build/debs/SHA256SUMS` and every `.buildinfo` must be equal. |
| What a release holds | `libfsutil_<version>_amd64.deb`, `libfsutil-dev_<version>_amd64.deb`, one `.buildinfo` per deb, `SHA256SUMS` |
| Release workflow | `.github/workflows/release.yml`, on a `v*.*.*` tag: the Quality gate, then cicd's `c-release.yml@v2.3.3` (kind lib), whose one job verifies the published release (the tag is `v<VERSION>`, every asset at its hash in `SHA256SUMS`). It builds and publishes no deb; by hand (`workflow_dispatch`) it builds twice on two runners and compares, publishing nothing. |
| Publication | by the train: a draft GitHub release with every asset, downloaded back and checked; the SSH-signed annotated tag `v<VERSION>` pushed alone; the draft published (`gh release edit v<VERSION> --draft=false --verify-tag`) and every asset checked again. |
| Signing | every commit and tag SSH-signed with the owner's key, authored by Roman Horshkov, with no AI trailer. Every commit since 8 Nov 2026 is signed; the newest tag (`v1.3.1`) verifies. |
| Branches | the work merged into `together`, `master` fast-forwarded to it, both pushed: `together` = `master` = origin. Quality runs on the push to `master`; Security weekly and on the tag. |
| Who pins it | by exact version and sha256 in their `deps.txt`: kyr (the platform manifest), kyr_core, kyr_lmdb, kyr_drive, kyr_estate, kyr_rms, kyr_server, and kyr_apply (linked statically). |

## Gaps against RELEASE-1

- RELEASE-1 says the release is published before the signed tag is pushed. Here, as in `docs/TEST_AND_DEMO.md` §2, a complete draft
  comes before the tag and is published seconds after it: publishing first would let GitHub make the tag itself, unsigned. The
  Release run waits for the publication (up to about 30 minutes). The rule's words and the practice differ; one of them should move.
