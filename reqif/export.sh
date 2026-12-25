#!/bin/sh
# Purpose: Regenerate reqif/AgenticMBD.reqif from the StrictDoc documents in reqs/.
# Rationale: Requirements Toolbox imports ReqIF, not SDoc; StrictDoc writes ReqIF with every
#   requirement and every parent relation, so the Simulink links trace to the same IDs.
# Assumptions: strictdoc is on PATH or in STRICTDOC; reqs/ holds the irs ocd sdd srs sss td tp folders.
# Constraints: Only the .sdoc folders are exported; the Markdown files in reqs/ are not requirements.
# Reference: plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
strictdoc=${STRICTDOC:-strictdoc}
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
mkdir "$work/src"
for d in irs ocd sdd srs sss td tp; do
    cp -r "$root/reqs/$d" "$work/src/"
done
(cd "$work/src" && "$strictdoc" export --formats reqif-sdoc --output-dir "$work/out" . >/dev/null)
cp "$work/out/reqif/output.reqif" "$root/reqif/AgenticMBD.reqif"
