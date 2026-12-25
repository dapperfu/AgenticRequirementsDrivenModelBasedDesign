function [y, iirOut] = amFastModel(potNorm, gain)
% Purpose: 5 ms fast model (SSS008): second-order IIR low-pass on the normalized POT, then a PID
%   loop that drives a first-order plant to gain times the filtered POT.
% Rationale: Fixed coefficients and explicit state keep the step bounded; nonfinite inputs or
%   states reset the loop to its initial state instead of propagating NaN (SSS008 finite checks).
% Constraints: Fixed-size scalars, no allocation; Ts = 5 ms.
% Reference: Req: SSS008, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SRS015, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
persistent x1 x2 integ prevErr plant
if isempty(x1)
    x1 = single(0); x2 = single(0); integ = single(0); prevErr = single(0); plant = single(0);
end
ts = single(0.005);
% Butterworth low-pass, fc = 5 Hz at fs = 200 Hz (direct form II transposed).
b = single([0.00554271721028068, 0.0110854344205614, 0.00554271721028068]);
a = single([1, -1.77863177782458, 0.800802646665708]);
u = single(potNorm);
if ~isfinite(u)
    u = single(0);
end
f = b(1) * u + x1;
x1 = b(2) * u - a(2) * f + x2;
x2 = b(3) * u - a(3) * f;
setpoint = single(gain) * f;
err = setpoint - plant;
integ = min(max(integ + err * ts, single(-10)), single(10));   % anti-windup clamp
deriv = (err - prevErr) / ts;
prevErr = err;
cmd = single(2.0) * err + single(5.0) * integ + single(0.01) * deriv;
plant = plant + (cmd - plant) * (ts / single(0.05));          % plant time constant 50 ms
if ~(isfinite(x1) && isfinite(x2) && isfinite(integ) && isfinite(plant))
    x1 = single(0); x2 = single(0); integ = single(0); prevErr = single(0); plant = single(0);
end
y = plant;
iirOut = f;   % IIR stage output, observed separately by SIL-24
end
