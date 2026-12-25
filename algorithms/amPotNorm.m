function potNorm = amPotNorm(potRaw, overrideEn, override)
% Purpose: Normalized POT (0..1) from the 12-bit raw code, or the XCP override when enabled.
% Rationale: SIL-24..28 drive the algorithms from a calibrated POT value instead of the ADC. One
%   helper keeps every rate's view of the POT the same.
% Constraints: Output clamped to 0..1; a nonfinite override counts as 0.
% Reference: Req: SRS015, plans/20261225_094930_sil-test-failure-fixes.md
if overrideEn ~= 0
    v = single(override);
    if ~isfinite(v)
        v = single(0);
    end
else
    v = single(potRaw) / single(4095);
end
potNorm = min(max(v, single(0)), single(1));
end
