function [peakBin, matTrace, root] = amSlowModel(buf, potNorm, workload)
% Purpose: 100 ms slow model (SSS008): 128-point FFT of buffered POT samples, bounded iterative
%   8x8 matrix multiplication and a Newton solver, with workload setting the iteration count.
% Rationale: workload = 0 disables the optional iterations (matrix and solver); the FFT always
%   runs. Every loop has a fixed upper bound, so the worst case is the workload maximum (256).
% Constraints: Fixed-size arrays, no allocation; results checked finite before use.
% Reference: Req: SSS008, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SRS015, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
x = single(buf) / single(4095);
x = x - sum(x) / single(128);          % remove DC so the peak is a real tone
spec = abs(fft(x));
[~, idx] = max(spec(2:64));
peakBin = uint32(idx);                  % bin 1..63 above DC
n = min(workload, uint32(256));
m = single(eye(8)) * single(0.5) + single(0.01);
acc = single(eye(8));
for k = uint32(1):uint32(256)
    if k > n
        break
    end
    acc = acc * m;
    acc = acc / max(single(1), max(abs(acc(:))));   % keep the product bounded
end
matTrace = trace(acc);
% Newton solver for r^3 + r - c = 0 with c = 1 + potNorm (one real root).
c = single(1) + single(potNorm);
r = single(1);
iters = min(n, uint32(20));
for k = uint32(1):uint32(20)
    if k > iters
        break
    end
    r = r - (r^3 + r - c) / (single(3) * r^2 + single(1));
end
if ~isfinite(r)
    r = single(0);
end
if ~isfinite(matTrace)
    matTrace = single(0);
end
root = r;
end
