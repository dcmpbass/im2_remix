#!/usr/bin/env bash
# v1.10 — Regenerate im2_remix locally.
set -euo pipefail
here=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)
exec bash "$here/../../common/install_owned_disc_v1_09.sh" im2 im2_remix "$here" \
    im2_overrides_v1_04 im2_overrides_float_v1_02 "$@"
