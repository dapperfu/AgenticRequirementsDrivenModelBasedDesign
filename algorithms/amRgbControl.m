function [dutyR, dutyG, dutyB, active] = amRgbControl(sw1, sw2, rgbMode, r, g, b, potNorm, heartbeat)
% Purpose: 10 ms RGB control (SRS016, SSS009): debounce SW1/SW2, keep the active mode, and compute
%   the three channel intensities (0..1) for the software PWM.
% Rationale: Mode 0 uses the calibrated rgb_r/g/b, mode 1 maps POT from blue to red, mode 2 maps the
%   heartbeat to green. Event order inside one step is fixed: a new rgb_mode written over XCP is
%   applied first, then a debounced SW1 press (next mode) or SW2 press (back to XCP mode 0), so a
%   switch press in the same step wins.
% Constraints: A press is accepted after 3 equal samples (30 ms) and acts on the rising edge.
% Reference: Req: SRS016, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SSS009, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
persistent mode lastCal cnt1 cnt2 st1 st2
if isempty(mode)
    mode = uint8(0); lastCal = uint8(0); cnt1 = uint8(0); cnt2 = uint8(0); st1 = false; st2 = false;
end
calMode = min(rgbMode, uint8(2));
if calMode ~= lastCal
    mode = calMode;
    lastCal = calMode;
end
[st1, cnt1, press1] = debounce(sw1, st1, cnt1);
[st2, cnt2, press2] = debounce(sw2, st2, cnt2);
if press1
    mode = mod(mode + uint8(1), uint8(3));
end
if press2
    mode = uint8(0);
end
p = min(max(single(potNorm), single(0)), single(1));
if ~isfinite(p)
    p = single(0);
end
switch mode
    case uint8(1)
        dutyR = p; dutyG = single(0); dutyB = single(1) - p;
    case uint8(2)
        dutyR = single(0); dutyG = single(heartbeat) / single(255); dutyB = single(0);
    otherwise
        dutyR = single(r) / single(255); dutyG = single(g) / single(255); dutyB = single(b) / single(255);
end
active = mode;
end

function [state, cnt, press] = debounce(raw, state, cnt)
% Accept a new switch level after three equal consecutive samples; report the press edge.
press = false;
if logical(raw) ~= state
    cnt = cnt + uint8(1);
    if cnt >= uint8(3)
        state = logical(raw);
        cnt = uint8(0);
        press = state;
    end
else
    cnt = uint8(0);
end
end
