function amTraceSet(pad, level, mode)
% Purpose: Application-mode trace hook (SSS013, SDD003): drive one trace GPIO through the library
%   GPIO HAL at the entry (level 1) or exit (level 0) of a traced rate subsystem.
% Rationale: SDD003 allows a documented HAL hook that still uses library GPIO. mode is a
%   non-tunable build constant, so with mode ~= 1 (disabled or scheduler trace) code generation drops
%   the call and the instrumentation is compiled out. Host simulation never calls the HAL (SSS003).
% Constraints: One direct GPIO write; bounded and nonblocking.
% Reference: Req: SSS013, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SDD003, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
if mode == 1 && coder.target('Rtw')
    coder.cinclude('dk_hal.h');
    coder.ceval('dk_gpio_write', uint16(pad), uint8(level));
end
end
