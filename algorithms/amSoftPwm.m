function on = amSoftPwm(duty)
% Purpose: Software PWM of one RGB channel at the 1 ms rate (SSS009): the onboard LEDs are on/off
%   pads, so intensity is the share of 1 ms steps the LED is on.
% Rationale: First-order sigma-delta keeps the average exact for any duty and spreads the on-steps,
%   which flickers less than a fixed-period PWM at the same step rate.
% Constraints: duty is clamped to 0..1; nonfinite duty turns the LED off (safe state, SRS017).
% Reference: Req: SSS009, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
persistent acc
if isempty(acc)
    acc = single(0);
end
d = single(duty);
if ~isfinite(d)
    d = single(0);
end
d = min(max(d, single(0)), single(1));
acc = acc + d;
on = acc >= single(1);
if on
    acc = acc - single(1);
end
end
