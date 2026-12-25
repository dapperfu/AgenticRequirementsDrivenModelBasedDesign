function amTraceInit(pads, mode)
% Purpose: Configure the four trace pads as outputs, low, before tracing starts (SSS013, SRS017).
% Rationale: In application mode no digital_output block owns PF4..PF7, so the hook sets them up
%   through the library GPIO HAL; the call is compiled out in the other modes.
% Reference: Req: SSS013, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
if mode == 1 && coder.target('Rtw')
    coder.cinclude('dk_hal.h');
    for k = 1:numel(pads)
        coder.ceval('dk_gpio_init', uint16(pads(k)), int32(1), int32(0), uint8(0));
    end
end
end
