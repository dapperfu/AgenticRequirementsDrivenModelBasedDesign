function est = amKalman(potNorm)
% Purpose: Optional 10 ms scalar Kalman estimator of the normalized POT (SSS008).
% Rationale: Random-walk model with fixed noise variances; the covariance stays bounded and a
%   nonfinite measurement skips the update.
% Reference: Req: SSS008, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
persistent x p
if isempty(x)
    x = single(0); p = single(1);
end
q = single(1e-4);   % process noise variance
r = single(1e-2);   % measurement noise variance
p = p + q;
z = single(potNorm);
if isfinite(z)
    k = p / (p + r);
    x = x + k * (z - x);
    p = (single(1) - k) * p;
end
if ~(isfinite(x) && isfinite(p))
    x = single(0); p = single(1);
end
est = x;
end
