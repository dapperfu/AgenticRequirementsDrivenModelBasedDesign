function buf = amPotBuffer(potRaw)
% Purpose: Keep the last 128 POT samples of the 1 ms rate for the 100 ms FFT (SSS008).
% Rationale: A circular buffer written only by the ADC rate (single writer, SSS006); the output is
%   the buffer in time order, handed to the slow rate through a rate transition.
% Constraints: Fixed 128 elements, bounded copy loop.
% Reference: Req: SSS008, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
persistent ring head
if isempty(ring)
    ring = zeros(128, 1, 'uint16'); head = uint32(0);
end
head = mod(head, uint32(128)) + uint32(1);
ring(head) = potRaw;
buf = zeros(128, 1, 'uint16');
for k = 1:128
    buf(k) = ring(mod(head + uint32(k) - uint32(1), uint32(128)) + uint32(1));
end
end
