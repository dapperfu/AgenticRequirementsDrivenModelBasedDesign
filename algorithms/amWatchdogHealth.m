function kick = amWatchdogHealth(alive, misses)
% Purpose: 1000 ms watchdog supervision (SRS017, SSS012): kick only when every supervised rate
%   advanced its alive counter since the last check and no new deadline miss was recorded.
% Rationale: A stalled rate stops its counter, so servicing stops and the SWT resets the MCU after
%   its timeout; the first check only records the counters.
% Constraints: alive and misses hold one entry per supervised rate.
% Reference: Req: SRS017, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SSS012, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
persistent lastAlive lastMiss started
if isempty(started)
    lastAlive = zeros(size(alive), 'uint32'); lastMiss = zeros(size(misses), 'uint32'); started = false;
end
healthy = all(alive ~= lastAlive) && all(misses == lastMiss);
kick = started && healthy;
lastAlive = alive;
lastMiss = misses;
started = true;
end
