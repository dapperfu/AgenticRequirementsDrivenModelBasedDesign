function file = buildAgenticMbd()
% Purpose: Generate AgenticMBD.slx, the DEVKIT-MPC5744P FreeRTOS I/O, XCP and real-time benchmark
%   model, from the requirements in reqs/ and the design in reqs/docs/design (Rev 0.2).
% Rationale: The model is an output of this script (user decision 6), so every block, pin, rate and
%   XCP object is reviewable as text. Each SDD004 rate is one atomic subsystem; cross-rate data goes
%   through explicit Rate Transition blocks (SSS006); every hardware block comes from the Path A
%   library devkit_MPC5744P_tlc (SSS002, OCD007).
% Assumptions: devkit_MPC5744P_init('tlc') has run; agenticMbdData defines the XCP objects.
% Constraints: Six rates (1, 5, 10, 20, 100, 1000 ms) = the library's six FreeRTOS rate tasks.
% Reference: Req: SDD001, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SDD004, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SDD006, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SSS007, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
root = fileparts(mfilename('fullpath'));
addpath(fullfile(root, 'algorithms'));
m = 'AgenticMBD';
lib = 'devkit_MPC5744P_tlc';
load_system(lib);
if bdIsLoaded(m)
    close_system(m, 0);
end
agenticMbdData();
new_system(m);
closer = onCleanup(@() close_system(m, 0));
configure(m);

L = [lib '/'];
buildConfigBlocks(m, L);
buildAdc(m, L);
buildRgbPwm(m, L);
buildXcp(m, L);
buildFast(m);
buildControl(m, L);
buildPeripheral(m, L);
buildSlow(m, L);
buildDiag(m, L);
connectRates(m);

file = fullfile(root, [m '.slx']);
save_system(m, file);
end

function configure(m)
% Target, runtime, solver and code options (SDD006, SRS001, SRS002, SRS004).
set_param(m, 'PreLoadFcn', ['addpath(fullfile(fileparts(which(''agenticMbdData'')), ''algorithms'')); ' ...
    'agenticMbdData;']);
set_param(m, 'SolverType', 'Fixed-step', 'Solver', 'FixedStepDiscrete', 'FixedStep', '0.001', ...
    'StopTime', '10', 'EnableMultiTasking', 'on', 'AutoInsertRateTranBlk', 'off');
set_param(m, 'SystemTargetFile', 'devkit_MPC5744P_tlc.tlc');
set_param(m, 'DkRuntime', 'FreeRTOS', 'DkMemory', 'Flash', 'DkGenerateDbc', 'on');
set_param(m, 'DefaultParameterBehavior', 'Inlined');
% The library gives each rate task 512 words (2048 bytes). The 100 ms FFT locals alone were
% 2176 bytes and overflowed into the next TCB, so locals past 1024 bytes go to static memory (SRS001).
% Reference: Req: SRS001, plans/20261225_094930_sil-test-failure-fixes.md
set_param(m, 'MaxStackSize', '1024');
% Scheduler-mode trace builds the FreeRTOS switch hooks (library patch P5, SSS013).
if evalin('base', 'AM_TRACE_MODE') == 2
    set_param(m, 'CustomDefine', 'DK_TRACE_SCHEDULER=1');
end
end

function buildConfigBlocks(m, L)
% Module configuration blocks (HW-01-6): clocks, both FlexCAN modules, UART pads, ADCs, eTimer_0.
% Reference: Req: IRS001, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
add_block([L 'Clock Config'], [m '/ClockConfig'], 'Position', [20 20 160 70]);
add_block([L 'FlexCAN Config'], [m '/Can0Config'], 'Position', [20 90 160 140], ...
    'module', 'FlexCAN_0 (PB0 TX, PB1 RX)', 'bitrate', '500 kbit/s');
add_block([L 'FlexCAN Config'], [m '/Can1Config'], 'Position', [20 160 160 210], ...
    'module', 'FlexCAN_1 (PA14 TX, PA15 RX)', 'bitrate', '500 kbit/s');
add_block([L 'UART Config'], [m '/UartConfig'], 'Position', [20 230 160 280], ...
    'pins', 'PF14 TX, PF15 RX (J3-14, J3-16)', 'baud', '115200 bit/s');
add_block([L 'ADC Config'], [m '/Adc0Config'], 'Position', [20 300 160 350], 'module', 'ADC_0');
add_block([L 'ADC Config'], [m '/Adc1Config'], 'Position', [20 370 160 420], 'module', 'ADC_1');
add_block([L 'eTimer_0 Config'], [m '/Etimer0Config'], 'Position', [20 440 160 490], ...
    'prescale', '1.25 MHz (800 ns steps, periods up to 52.43 ms)', 'pad_ch0', 'PA0', 'pad_ch1', 'PA1');
end

function buildAdc(m, L)
% 1 ms ADC rate: POT and external ADC sampling, POT buffer for the FFT (SDD004, SRS007).
% Reference: Req: SRS007, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
s = newRate(m, 'Rate1ms_Adc', 0.001, [260 20]);
add_block([L 'Board Potentiometer'], [s '/Pot'], 'sample_time', '0.001');
add_block([L 'ADC Single Conversion'], [s '/AdcExt0'], 'module', 'ADC_0', 'channel', 'Channel 1', ...
    'sample_time', '0.001');
add_block([L 'ADC Single Conversion'], [s '/AdcExt1'], 'module', 'ADC_0', 'channel', 'Channel 14', ...
    'sample_time', '0.001');
add_block('simulink/Signal Routing/Mux', [s '/AdcMux'], 'Inputs', '2');
add_line(s, 'AdcExt0/1', 'AdcMux/1');
add_line(s, 'AdcExt1/1', 'AdcMux/2');
% A Mux is virtual; the copy gives adc_ext one contiguous buffer to export.
add_block('simulink/Signal Attributes/Signal Conversion', [s '/AdcCopy'], 'ConversionOutput', ...
    'Signal copy');
add_line(s, 'AdcMux/1', 'AdcCopy/1');
meas(s, 'AdcCopy', 1, 'adc_ext');
term(s, 'AdcCopy/1');
mlFcn(s, 'PotBuffer', 'function buf = f(potRaw)\nbuf = amPotBuffer(potRaw);', {}, {'buf', 'uint16'});
add_line(s, 'Pot/1', 'PotBuffer/1');
meas(s, 'Pot', 1, 'pot_raw');
outport(s, 'PotRaw', 1);
outport(s, 'PotBuf', 2);
outport(s, 'Alive', 3);
add_line(s, 'Pot/1', 'PotRaw/1');
add_line(s, 'PotBuffer/1', 'PotBuf/1');
alive(s, 'Alive');
terms(s, {'Pot/2', 'AdcExt0/2', 'AdcExt1/2'});
trace(s, 84, ['persistent done\nif isempty(done)\n    done = true;\n' ...
    '    amTraceInit([84 85 86 87], AM_TRACE_MODE);\nend\n']);
end

function buildRgbPwm(m, L)
% 1 ms software PWM of the onboard RGB LED; the duty comes from the 10 ms control rate (SSS009).
% Reference: Req: SSS009, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
s = newRate(m, 'Rate1ms_RgbPwm', 0.001, [260 200]);
colors = {'Red', 'Green', 'Blue'};
for k = 1:3
    inport(s, ['Duty' colors{k}], k);
    mlFcn(s, ['SoftPwm' colors{k}], 'function on = f(duty)\non = amSoftPwm(duty);', {}, {'on', 'boolean'});
    add_block([L 'Board RGB LED Channel'], [s '/Led' colors{k}], 'color', colors{k}, 'sample_time', '0.001');
    add_line(s, ['Duty' colors{k} '/1'], ['SoftPwm' colors{k} '/1']);
    add_line(s, ['SoftPwm' colors{k} '/1'], ['Led' colors{k} '/1']);
    term(s, ['Led' colors{k} '/1']);
end
end

function buildXcp(m, L)
% XCP on FlexCAN_0, 500 kbit/s, CRO 0x555, DTO 0x556, 11-bit, serviced every 1 ms (SRS009, IRS003).
% Reference: Req: SRS009, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: IRS003, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
s = newRate(m, 'Rate1ms_Xcp', 0.001, [260 380]);
add_block([L 'XCP Server on CAN'], [s '/XcpCan'], 'module', 'FlexCAN_0', 'cro_id', '1365', ...
    'dto_id', '1366', 'extended', 'Standard (11-bit)', 'station_id', '''AgenticMBD''', ...
    'sample_time', '0.001');
trace(s, 87, '');
end

function buildFast(m)
% 5 ms fast model: IIR and PID on the normalized POT (SSS008).
% Reference: Req: SSS008, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
s = newRate(m, 'Rate5ms_Fast', 0.005, [560 20]);
inport(s, 'PotRaw', 1);
mlFcn(s, 'FastModel', ['function [y, iir] = f(potRaw)\ng = gain;\nif ~isfinite(g)\n    g = single(1);\nend\n' ...
    'g = min(max(g, single(0)), single(10));\n[y, iir] = amFastModel(amPotNorm(potRaw, cal_pot_override_en, cal_pot_override), g);'], ...
    {'gain', 'cal_pot_override_en', 'cal_pot_override'}, {'y', 'single'; 'iir', 'single'});
% IIR stage observed for SIL-24.
% Reference: Req: SRS018, plans/20261225_094930_sil-test-failure-fixes.md
meas(s, 'FastModel', 2, 'alg_iir_out');
term(s, 'FastModel/2');
add_line(s, 'PotRaw/1', 'FastModel/1');
meas(s, 'FastModel', 1, 'algorithm_out');
term(s, 'FastModel/1');
outport(s, 'Alive', 1);
alive(s, 'Alive');
end

function buildControl(m, L)
% 10 ms control rate: RGB mode and switches, GPIO, FlexPWM, Kalman (SDD004, SRS006, SRS016).
% Reference: Req: SRS006, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SRS016, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SRS007, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
s = newRate(m, 'Rate10ms_Control', 0.01, [560 200]);
inport(s, 'PotRaw', 1);
inport(s, 'Heartbeat', 2);
add_block([L 'Board User Switch'], [s '/Sw1'], 'sw', 'SW1', 'sample_time', '0.01');
add_block([L 'Board User Switch'], [s '/Sw2'], 'sw', 'SW2', 'sample_time', '0.01');
mlFcn(s, 'RgbControl', ['function [dr, dg, db, active, out, pn] = f(sw1, sw2, potRaw, hb)\n' ...
    'pn = amPotNorm(potRaw, cal_pot_override_en, cal_pot_override);\n' ...
    '[dr, dg, db, active] = amRgbControl(sw1, sw2, rgb_mode, rgb_r, rgb_g, rgb_b, pn, hb);\n' ...
    'out = uint8(round([dr; dg; db] * single(255)));'], {'rgb_mode', 'rgb_r', 'rgb_g', 'rgb_b', 'cal_pot_override_en', 'cal_pot_override'}, ...
    {'dr', 'single'; 'dg', 'single'; 'db', 'single'; 'active', 'uint8'; 'out', 'uint8'; 'pn', 'single'});
% LED duty as 0..255 and the POT the algorithms see, observed for SIL-08 and SIL-28.
% Reference: Req: SRS018, plans/20261225_094930_sil-test-failure-fixes.md
meas(s, 'RgbControl', 5, 'rgb_out');
meas(s, 'RgbControl', 6, 'pot_norm');
terms(s, {'RgbControl/5', 'RgbControl/6'});
add_line(s, 'Sw1/1', 'RgbControl/1');
add_line(s, 'Sw2/1', 'RgbControl/2');
add_line(s, 'PotRaw/1', 'RgbControl/3');
add_line(s, 'Heartbeat/1', 'RgbControl/4');
meas(s, 'RgbControl', 4, 'rgb_active');
term(s, 'RgbControl/4');
names = {'DutyRed', 'DutyGreen', 'DutyBlue'};
for k = 1:3
    outport(s, names{k}, k);
    add_line(s, sprintf('RgbControl/%d', k), [names{k} '/1']);
end
mlFcn(s, 'Kalman', 'function est = f(potRaw)\nest = amKalman(amPotNorm(potRaw, cal_pot_override_en, cal_pot_override));', {'cal_pot_override_en', 'cal_pot_override'}, ...
    {'est', 'single'});
add_line(s, 'PotRaw/1', 'Kalman/1');
meas(s, 'Kalman', 1, 'kalman_est');
term(s, 'Kalman/1');
% GPIO inputs PE7, PE0, PE6, PE2 packed into gpio_in; gpio_out bits to PD5..PD8 (IRS001).
inPads = {'PE[7] (71)', 'PE[0] (64)', 'PE[6] (70)', 'PE[2] (66)'};
outPads = {'PD[5] (53)', 'PD[6] (54)', 'PD[7] (55)', 'PD[8] (56)'};
mlFcn(s, 'GpioPack', ['function y = f(b0, b1, b2, b3)\ny = uint8(b0) + bitshift(uint8(b1), 1) + ' ...
    'bitshift(uint8(b2), 2) + bitshift(uint8(b3), 3);'], {}, {'y', 'uint8'});
mlFcn(s, 'GpioUnpack', ['function [o0, o1, o2, o3] = f()\nv = min(gpio_out, uint8(15));\n' ...
    'o0 = bitget(v, 1) ~= 0;\no1 = bitget(v, 2) ~= 0;\no2 = bitget(v, 3) ~= 0;\no3 = bitget(v, 4) ~= 0;'], ...
    {'gpio_out'}, {'o0', 'boolean'; 'o1', 'boolean'; 'o2', 'boolean'; 'o3', 'boolean'});
for k = 1:4
    add_block([L 'SIUL2 Digital Input'], sprintf('%s/GpioIn%d', s, k - 1), 'pad', inPads{k}, ...
        'pull', 'Pull-down', 'sample_time', '0.01');
    add_line(s, sprintf('GpioIn%d/1', k - 1), sprintf('GpioPack/%d', k));
    term(s, sprintf('GpioIn%d/2', k - 1));
    add_block([L 'SIUL2 Digital Output'], sprintf('%s/GpioOut%d', s, k - 1), 'pad', outPads{k}, ...
        'init_level', 'Low (0)', 'sample_time', '0.01');
    add_line(s, sprintf('GpioUnpack/%d', k), sprintf('GpioOut%d/1', k - 1));
    term(s, sprintf('GpioOut%d/1', k - 1));
end
meas(s, 'GpioPack', 1, 'gpio_in');
term(s, 'GpioPack/1');
% FlexPWM_0 A0..A3 on PD10, PC7, PG3, PG6 with calibrated duty and frequency (SRS006, IRS001).
pads = [58 39 99 102];
freqs = [1000 2000 3000 4000];
mlFcn(s, 'PwmCal', ['function [duty, hz] = f()\nduty = single(min(pwm, uint16(1000))) / single(1000);\n' ...
    'hz = min(max(pwm_hz, uint32(20)), uint32(20000));'], {'pwm', 'pwm_hz'}, ...
    {'duty', 'single'; 'hz', 'uint32'});
set_param([s '/PwmCal'], 'Position', [300 600 400 660]);
for k = 1:4
    add_block('simulink/Signal Routing/Selector', sprintf('%s/Duty%d', s, k - 1), ...
        'InputPortWidth', '4', 'Indices', num2str(k));
    add_block('simulink/Signal Routing/Selector', sprintf('%s/Hz%d', s, k - 1), ...
        'InputPortWidth', '4', 'Indices', num2str(k));
    add_block([L 'FlexPWM Output'], sprintf('%s/Pwm%d', s, k - 1), 'module', 'FlexPWM_0', ...
        'submodule', sprintf('Submodule %d', k - 1), 'channel', 'A', 'pad', num2str(pads(k)), ...
        'frequency_hz', num2str(freqs(k)), 'sample_time', '0.01');
    add_line(s, 'PwmCal/1', sprintf('Duty%d/1', k - 1));
    add_line(s, 'PwmCal/2', sprintf('Hz%d/1', k - 1));
    add_line(s, sprintf('Duty%d/1', k - 1), sprintf('Pwm%d/1', k - 1));
    add_line(s, sprintf('Hz%d/1', k - 1), sprintf('Pwm%d/2', k - 1));
    term(s, sprintf('Pwm%d/1', k - 1));
end
outport(s, 'Alive', 4);
alive(s, 'Alive');
trace(s, 85, '');
end

function buildPeripheral(m, L)
% 20 ms peripheral rate: capture, compare, FlexCAN1 and UART (SDD004, SRS007, SRS008, IRS005, IRS006).
% Reference: Req: SRS008, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SDD002, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: IRS005, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: IRS006, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
s = newRate(m, 'Rate20ms_Periph', 0.02, [860 20]);
% Captures on eTimer_0 ch 0/1 (PA0, PA1); counter clock 1.25 MHz from Etimer0Config.
for k = 1:2
    add_block([L 'eTimer Capture'], sprintf('%s/Cap%d', s, k - 1), 'module', 'eTimer_0', ...
        'channel', sprintf('Channel %d', k - 1), 'sample_time', '0.02');
end
mlFcn(s, 'CaptureCalc', ['function [hz, permille, valid] = f(p0, h0, f0, p1, h1, f1)\n' ...
    'persistent age\nif isempty(age)\n    age = uint8([255; 255]);\nend\n' ...
    'fresh = [f0; f1];\nfor k = 1:2\n    if fresh(k)\n        age(k) = uint8(0);\n' ...
    '    elseif age(k) < 255\n        age(k) = age(k) + uint8(1);\n    end\nend\n' ...
    'valid = uint8(age <= 5);\n' ...
    'p = [p0; p1];\nh = [h0; h1];\nhz = zeros(2, 1, ''uint32'');\npermille = zeros(2, 1, ''uint32'');\n' ...
    'for k = 1:2\n    if p(k) ~= 0\n        hz(k) = uint32(1250000 / double(p(k)));\n' ...
    '        permille(k) = uint32(min(1000, double(h(k)) * 1000 / double(p(k))));\n    end\nend'], {}, ...
    {'hz', 'uint32'; 'permille', 'uint32'; 'valid', 'uint8'});
add_line(s, 'Cap0/1', 'CaptureCalc/1');
add_line(s, 'Cap0/2', 'CaptureCalc/2');
add_line(s, 'Cap0/3', 'CaptureCalc/3');
add_line(s, 'Cap1/1', 'CaptureCalc/4');
add_line(s, 'Cap1/2', 'CaptureCalc/5');
add_line(s, 'Cap1/3', 'CaptureCalc/6');
terms(s, {'Cap0/4', 'Cap1/4'});
% A capture is valid while an edge arrived in the last 5 jobs (100 ms), SIL-10 timeout policy.
% Reference: Req: SRS018, plans/20261225_094930_sil-test-failure-fixes.md
meas(s, 'CaptureCalc', 3, 'capture_valid');
term(s, 'CaptureCalc/3');
meas(s, 'CaptureCalc', 1, 'capture_hz');
meas(s, 'CaptureCalc', 2, 'capture_permille');
terms(s, {'CaptureCalc/1', 'CaptureCalc/2'});
% COMPARE0/1 on eTimer_2 ETC3 PA7 and ETC4 PA8, 50 % duty, calibrated frequency (SDD002).
mlFcn(s, 'CompareCal', ['function [duty, hz0, hz1] = f()\nduty = single(0.5);\n' ...
    'hz = min(max(compare_hz, uint32(1)), uint32(20000));\nhz0 = hz(1);\nhz1 = hz(2);'], ...
    {'compare_hz'}, {'duty', 'single'; 'hz0', 'uint32'; 'hz1', 'uint32'});
outs = {'eTimer_2 ETC3 on PA7', 'eTimer_2 ETC4 on PA8'};
fq = {'100 Hz (50000 duty steps)', '200 Hz (50000 duty steps)'};
for k = 1:2
    add_block([L 'eTimer PWM Output'], sprintf('%s/Compare%d', s, k - 1), 'output', outs{k}, ...
        'frequency_hz', fq{k}, 'sample_time', '0.02');
    add_line(s, 'CompareCal/1', sprintf('Compare%d/1', k - 1));
    add_line(s, sprintf('CompareCal/%d', k + 1), sprintf('Compare%d/2', k - 1));
    term(s, sprintf('Compare%d/1', k - 1));
end
% FlexCAN1: TX 0x300 DLC 8 every 20 ms, RX 0x301 counted (user decision 7, IRS005).
mlFcn(s, 'Can1Logic', ['function [tx, count, txN] = f(fresh)\npersistent seq n txCount\nif isempty(seq)\n' ...
    '    seq = uint8(0);\n    n = uint32(0);\n    txCount = uint32(0);\nend\nseq = seq + uint8(1);\nif fresh\n    n = n + uint32(1);\nend\n' ...
    'tx = zeros(8, 1, ''uint8'');\ntx(1) = seq;\ntx(5) = uint8(bitshift(n, -24));\n' ...
    'tx(6) = uint8(bitand(bitshift(n, -16), uint32(255)));\ntx(7) = uint8(bitand(bitshift(n, -8), uint32(255)));\n' ...
    'tx(8) = uint8(bitand(n, uint32(255)));\ncount = n;\ntxCount = txCount + uint32(1);\ntxN = txCount;'], ...
    {}, {'tx', 'uint8'; 'count', 'uint32'; 'txN', 'uint32'});
add_block([L 'FlexCAN Receive'], [s '/Can1Rx'], 'module', 'FlexCAN_1', 'id', '769', ...
    'extended', 'Standard (11-bit)', 'id_mask', '2047', 'sample_time', '0.02');
add_block([L 'FlexCAN Transmit'], [s '/Can1Tx'], 'module', 'FlexCAN_1', 'id', '768', ...
    'extended', 'Standard (11-bit)', 'dlc', '8 bytes', 'sample_time', '0.02');
add_line(s, 'Can1Rx/3', 'Can1Logic/1');
terms(s, {'Can1Rx/1', 'Can1Rx/2'});
% Receive overruns: Can1Rx status is DK_E_OVERFLOW (5) when a frame was lost in the mailbox (SIL-12).
% Reference: Req: IRS011
mlFcn(s, 'Can1Overflow', ['function n = f(status)\npersistent c\nif isempty(c)\n    c = uint32(0);\nend\n' ...
    'if status == uint8(5)\n    c = c + uint32(1);\nend\nn = c;'], {}, {'n', 'uint32'});
add_line(s, 'Can1Rx/4', 'Can1Overflow/1');
meas(s, 'Can1Overflow', 1, 'can1_rx_overflow');
term(s, 'Can1Overflow/1');
% Data output names the DBC receive frame (IRS009).
% Reference: Req: IRS009, plans/20261225_014957_library-tofix-closeout.md
nameLine(s, 'Can1Rx', 1, 'Can1RxApp');
add_line(s, 'Can1Logic/1', 'Can1Tx/1');
nameLine(s, 'Can1Logic', 1, 'Can1App');
term(s, 'Can1Tx/1');
meas(s, 'Can1Logic', 2, 'can1_rx_count');
term(s, 'Can1Logic/2');
% Frames handed to FlexCAN1 transmit, SIL-12.
% Reference: Req: SRS018, plans/20261225_094930_sil-test-failure-fixes.md
meas(s, 'Can1Logic', 3, 'can1_tx_count');
term(s, 'Can1Logic/3');
% One-shot CAN1 frame 0x302: each change of cal_can1_tx_request to a nonzero value sends one frame
% and counts it, so XCP can request a frame without disturbing the periodic 0x300 (SIL-12).
% Reference: Req: IRS005
mlFcn(s, 'Can1OneShot', ['function [send, tx, n] = f()\npersistent last c\nif isempty(last)\n' ...
    '    last = uint8(0);\n    c = uint32(0);\nend\nsend = (cal_can1_tx_request ~= last) && (cal_can1_tx_request ~= uint8(0));\n' ...
    'last = cal_can1_tx_request;\nif send\n    c = c + uint32(1);\nend\n' ...
    'tx = zeros(8, 1, ''uint8'');\ntx(1) = cal_can1_tx_request;\ntx(5) = uint8(bitshift(c, -24));\n' ...
    'tx(6) = uint8(bitand(bitshift(c, -16), uint32(255)));\ntx(7) = uint8(bitand(bitshift(c, -8), uint32(255)));\n' ...
    'tx(8) = uint8(bitand(c, uint32(255)));\nn = c;'], {'cal_can1_tx_request'}, ...
    {'send', 'boolean'; 'tx', 'uint8'; 'n', 'uint32'});
e = [s '/Can1OneShotTx'];
add_block('simulink/Ports & Subsystems/Enabled Subsystem', e);
delete_line(e, 'In1/1', 'Out1/1');
delete_block([e '/Out1']);
add_block([L 'FlexCAN Transmit'], [e '/Tx'], 'module', 'FlexCAN_1', 'id', '770', ...
    'extended', 'Standard (11-bit)', 'dlc', '8 bytes', 'sample_time', '-1');
add_line(e, 'In1/1', 'Tx/1');
nameLine(e, 'In1', 1, 'Can1OneShot');
term(e, 'Tx/1');
add_line(s, 'Can1OneShot/1', 'Can1OneShotTx/Enable');
add_line(s, 'Can1OneShot/2', 'Can1OneShotTx/1');
meas(s, 'Can1OneShot', 3, 'can1_tx_oneshot_count');
term(s, 'Can1OneShot/3');
% UART loopback pattern on J3-14/J3-16: 8 bytes out, received bytes counted (IRS006).
mlFcn(s, 'UartLogic', ['function [tx, len, count] = f(rxCount)\npersistent seq n\nif isempty(seq)\n' ...
    '    seq = uint8(0);\n    n = uint32(0);\nend\ntx = zeros(8, 1, ''uint8'');\nfor k = 1:8\n' ...
    '    tx(k) = seq + uint8(k - 1);\nend\nseq = seq + uint8(8);\nlen = uint8(8);\n' ...
    'n = n + uint32(rxCount);\ncount = n;'], {}, {'tx', 'uint8'; 'len', 'uint8'; 'count', 'uint32'});
add_block([L 'LINFlexD UART Transmit'], [s '/UartTx'], 'sample_time', '0.02');
add_block([L 'LINFlexD UART Receive'], [s '/UartRx'], 'sample_time', '0.02');
add_line(s, 'UartRx/2', 'UartLogic/1');
terms(s, {'UartRx/1', 'UartRx/3'});
add_line(s, 'UartLogic/1', 'UartTx/1');
add_line(s, 'UartLogic/2', 'UartTx/2');
terms(s, {'UartTx/1', 'UartTx/2'});
meas(s, 'UartLogic', 3, 'uart_rx_count');
term(s, 'UartLogic/3');
outport(s, 'Alive', 1);
alive(s, 'Alive');
end

function buildSlow(m, L)
% 100 ms rate: heartbeat CAN frame and XCP measurement from one snapshot, slow model (SRS010, SSS008).
% Reference: Req: SRS010, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: IRS004, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
s = newRate(m, 'Rate100ms_Slow', 0.1, [860 200]);
inport(s, 'PotBuf', 1);
inport(s, 'PotRaw', 2);
mlFcn(s, 'HeartbeatCounter', ['function hb = f()\npersistent c\nif isempty(c)\n' ...
    '    c = uint8(255);\nend\nc = uint8(mod(uint16(c) + uint16(1), uint16(256)));\nhb = c;'], {}, {'hb', 'uint8'});
% uint8 addition saturates in MATLAB; widen and take mod 256 so 0xFF wraps to 0x00 (SRS010).
% Reference: Req: SRS010, plans/20261225_094930_sil-test-failure-fixes.md
% DLC 1 frame: byte 0 is the counter, the Constant pads the block's fixed 8-byte input (IRS004).
add_block('simulink/Sources/Constant', [s '/HeartbeatPad'], 'Value', 'zeros(7, 1)', ...
    'OutDataTypeStr', 'uint8', 'SampleTime', '0.1');
add_block('simulink/Signal Routing/Mux', [s '/HeartbeatFrame'], 'Inputs', '2');
add_line(s, 'HeartbeatCounter/1', 'HeartbeatFrame/1');
add_line(s, 'HeartbeatPad/1', 'HeartbeatFrame/2');
add_block([L 'FlexCAN Transmit'], [s '/HeartbeatTx'], 'module', 'FlexCAN_0', 'id', '256', ...
    'extended', 'Standard (11-bit)', 'dlc', '1 bytes', 'sample_time', '0.1');
add_line(s, 'HeartbeatFrame/1', 'HeartbeatTx/1');
nameLine(s, 'HeartbeatFrame', 1, 'Heartbeat');
term(s, 'HeartbeatTx/1');
meas(s, 'HeartbeatCounter', 1, 'heartbeat');
outport(s, 'Heartbeat', 1);
add_line(s, 'HeartbeatCounter/1', 'Heartbeat/1');
% Slow model between two STM readings: slow_ticks is its run time in STM counts (IRS011).
add_block([L 'STM Free-running Counter'], [s '/StmStart'], 'sample_time', '0.1', 'Priority', '10');
mlFcn(s, 'SlowModel', ['function [peak, t0, root] = f(buf, potRaw, stmStart)\n' ...
    '[peak, ~, root] = amSlowModel(buf, amPotNorm(potRaw, cal_pot_override_en, cal_pot_override), workload);\nt0 = stmStart;'], ...
    {'workload', 'cal_pot_override_en', 'cal_pot_override'}, {'peak', 'uint32'; 't0', 'uint32'; 'root', 'single'});
set_param([s '/SlowModel'], 'Priority', '20');
add_block([L 'STM Free-running Counter'], [s '/StmEnd'], 'sample_time', '0.1', 'Priority', '30');
mlFcn(s, 'SlowTiming', ['function [ticks, maxTicks] = f(t0, t1)\npersistent mx\nif isempty(mx)\n' ...
    '    mx = uint32(0);\nend\nticks = t1 - t0;\nif ticks > mx\n    mx = ticks;\nend\nmaxTicks = mx;'], ...
    {}, {'ticks', 'uint32'; 'maxTicks', 'uint32'});
set_param([s '/SlowTiming'], 'Priority', '40');
add_line(s, 'PotBuf/1', 'SlowModel/1');
add_line(s, 'PotRaw/1', 'SlowModel/2');
add_line(s, 'StmStart/1', 'SlowModel/3');
add_line(s, 'SlowModel/2', 'SlowTiming/1');
add_line(s, 'StmEnd/1', 'SlowTiming/2');
terms(s, {'StmStart/2', 'StmEnd/2'});
meas(s, 'SlowModel', 1, 'fft_peak_bin');
term(s, 'SlowModel/1');
% Solver result and STM time, observed for SIL-26 and SIL-32.
% Reference: Req: SRS018, plans/20261225_094930_sil-test-failure-fixes.md
meas(s, 'SlowModel', 3, 'alg_solver_out');
term(s, 'SlowModel/3');
meas(s, 'StmEnd', 1, 'stm_now');
meas(s, 'SlowTiming', 1, 'slow_ticks');
meas(s, 'SlowTiming', 2, 'slow_max_ticks');
terms(s, {'SlowTiming/1', 'SlowTiming/2'});
outport(s, 'Alive', 2);
alive(s, 'Alive');
trace(s, 86, '');
end

function buildDiag(m, L)
% 1000 ms diagnostics: task timing (SRS013), reset cause, PIT experiment, supervised watchdog (SSS012).
% Reference: Req: SRS013, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SRS017, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SSS012, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
s = newRate(m, 'Rate1000ms_Diag', 1, [1160 20]);
labels = {'Rate 0 (base rate)', 'Rate 1', 'Rate 2', 'Rate 3', 'Rate 4', 'Rate 5', 'Background (XCP)'};
for k = 1:7
    add_block([L 'Runtime Task Profile'], sprintf('%s/Prof%d', s, k - 1), 'task', labels{k}, ...
        'sample_time', '1');
    term(s, sprintf('Prof%d/2', k - 1));
end
add_block(sprintf('simulink/Math\nOperations/Matrix\nConcatenate'), [s '/ProfCat'], 'NumInputs', '7', 'Mode', ...
    'Multidimensional array', 'ConcatenateDimension', '2');
for k = 1:7
    add_line(s, sprintf('Prof%d/1', k - 1), sprintf('ProfCat/%d', k));
end
mlFcn(s, 'ProfileSplit', ['function [resp, mx, miss, jit, cpu, stack, slowMiss] = f(p)\n' ...
    'resp = p(1, :).'';\nmx = p(2, :).'';\nmiss = p(3, :).'';\njit = p(4, :).'';\ncpu = p(5, :).'';\n' ...
    'stack = p(6, :).'';\nslowMiss = p(3, 5);'], {}, {'resp', 'uint32'; 'mx', 'uint32'; 'miss', 'uint32'; ...
    'jit', 'uint32'; 'cpu', 'uint32'; 'stack', 'uint32'; 'slowMiss', 'uint32'});
add_line(s, 'ProfCat/1', 'ProfileSplit/1');
names = {'task_response_us', 'task_max_us', 'task_deadline_miss', 'task_jitter_us', ...
    'task_cpu_utilization', 'task_stack_high_water', 'slow_overruns'};
for k = 1:7
    meas(s, 'ProfileSplit', k, names{k});
    if k ~= 3
        term(s, sprintf('ProfileSplit/%d', k));
    end
end
add_block([L 'Reset Cause'], [s '/ResetCause'], 'sample_time', '1');
meas(s, 'ResetCause', 1, 'reset_cause');
terms(s, {'ResetCause/1', 'ResetCause/2'});
add_block([L 'PIT Channel Counter'], [s '/PitExperiment'], 'channel', 'PIT channel 1', ...
    'period_ticks', '40000000', 'sample_time', '1');
terms(s, {'PitExperiment/1', 'PitExperiment/2'});
% Watchdog: kicked only while every rate advanced and no new deadline miss (SRS017, SSS012).
for k = 1:5
    inport(s, sprintf('Alive%d', k - 1), k);
end
add_block('simulink/Signal Routing/Mux', [s '/AliveMux'], 'Inputs', '6');
for k = 1:5
    add_line(s, sprintf('Alive%d/1', k - 1), sprintf('AliveMux/%d', k));
end
alive(s, '');
add_line(s, 'AliveCounter/1', 'AliveMux/6');
mlFcn(s, 'WatchdogHealth', 'function kick = f(alive, miss)\nkick = amWatchdogHealth(alive, miss(1:6));', ...
    {}, {'kick', 'boolean'});
% SIL-31 stall injection: cal_stall_task = k freezes rate k's alive counter, so supervision stops
% servicing the watchdog as if that rate stalled.
% Reference: Req: SRS018, plans/20261225_094930_sil-test-failure-fixes.md
mlFcn(s, 'StallInject', ['function a = f(alive)\npersistent held\nif isempty(held)\n    held = alive;\nend\n' ...
    'k = double(cal_stall_task);\nif k >= 1 && k <= 5\n    alive(k) = held(k);\nend\nheld = alive;\na = alive;'], ...
    {'cal_stall_task'}, {'a', 'uint32'});
add_line(s, 'AliveMux/1', 'StallInject/1');
add_line(s, 'StallInject/1', 'WatchdogHealth/1');
add_line(s, 'ProfileSplit/3', 'WatchdogHealth/2');
add_block([L 'SWT Watchdog'], [s '/Watchdog'], 'timeout_ms', num2str(evalin('base', 'AM_WDG_TIMEOUT_MS')), ...
    'sample_time', '1');
add_line(s, 'WatchdogHealth/1', 'Watchdog/1');
term(s, 'Watchdog/1');
% Watchdog services counted, and init_done set once the first supervision step ran (SIL-30/31).
mlFcn(s, 'WdgCount', ['function [n, done] = f(kick)\npersistent c\nif isempty(c)\n    c = uint32(0);\nend\n' ...
    'if kick\n    c = c + uint32(1);\nend\nn = c;\ndone = uint8(1);'], {}, {'n', 'uint32'; 'done', 'uint8'});
add_line(s, 'WatchdogHealth/1', 'WdgCount/1');
meas(s, 'WdgCount', 1, 'wdg_service_count');
meas(s, 'WdgCount', 2, 'init_done');
terms(s, {'WdgCount/1', 'WdgCount/2'});
end

function connectRates(m)
% Explicit, deterministic rate transitions between the rate subsystems (SSS006 single writer).
% Reference: Req: SSS006, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
rt(m, 'Rate1ms_Adc/1', 'Rate5ms_Fast/1', 0.005, 'RtPotFast');
rt(m, 'Rate1ms_Adc/1', 'Rate10ms_Control/1', 0.01, 'RtPotControl');
rt(m, 'Rate1ms_Adc/2', 'Rate100ms_Slow/1', 0.1, 'RtPotBuf');
rt(m, 'Rate1ms_Adc/1', 'Rate100ms_Slow/2', 0.1, 'RtPotSlow');
rt(m, 'Rate100ms_Slow/1', 'Rate10ms_Control/2', 0.01, 'RtHeartbeat');
for k = 1:3
    rt(m, sprintf('Rate10ms_Control/%d', k), sprintf('Rate1ms_RgbPwm/%d', k), 0.001, sprintf('RtDuty%d', k));
end
rt(m, 'Rate1ms_Adc/3', 'Rate1000ms_Diag/1', 1, 'RtAlive0');
rt(m, 'Rate5ms_Fast/1', 'Rate1000ms_Diag/2', 1, 'RtAlive1');
rt(m, 'Rate10ms_Control/4', 'Rate1000ms_Diag/3', 1, 'RtAlive2');
rt(m, 'Rate20ms_Periph/1', 'Rate1000ms_Diag/4', 1, 'RtAlive3');
rt(m, 'Rate100ms_Slow/2', 'Rate1000ms_Diag/5', 1, 'RtAlive4');
end

function rt(m, src, dst, ts, name)
% One Rate Transition block from src to dst, with data integrity and determinism.
p = get_param([m '/' strtok(dst, '/')], 'Position');
n = numel(find_system(m, 'SearchDepth', 1, 'BlockType', 'RateTransition'));
add_block('simulink/Signal Attributes/Rate Transition', [m '/' name], 'Integrity', 'on', ...
    'Deterministic', 'on', 'OutPortSampleTime', num2str(ts), ...
    'Position', [p(1) - 90, 560 + 30 * n, p(1) - 60, 580 + 30 * n]);
add_line(m, src, [name '/1'], 'autorouting', 'smart');
add_line(m, [name '/1'], dst, 'autorouting', 'smart');
end

function s = newRate(m, name, ts, xy)
% Empty atomic subsystem running at one model rate.
s = [m '/' name];
add_block('simulink/Ports & Subsystems/Subsystem', s, 'Position', [xy xy + [200 120]]);
delete_line(s, 'In1/1', 'Out1/1');
delete_block([s '/In1']);
delete_block([s '/Out1']);
set_param(s, 'TreatAsAtomicUnit', 'on', 'SystemSampleTime', num2str(ts));
end

function inport(s, name, k)
add_block('simulink/Sources/In1', [s '/' name], 'Port', num2str(k));
end

function outport(s, name, k)
add_block('simulink/Sinks/Out1', [s '/' name], 'Port', num2str(k));
end

function alive(s, out)
% Alive counter of one rate for watchdog supervision; wired to outport out when given.
add_block(sprintf('simulink/Sources/Counter\nFree-Running'), [s '/AliveCounter'], 'NumBits', '32');
if ~isempty(out)
    add_line(s, 'AliveCounter/1', [out '/1']);
end
end

function blk = mlFcn(s, name, code, params, outs)
% MATLAB Function block with the given body; params are tunable workspace parameters and outs
% fixes each output's data type.
blk = [s '/' name];
add_block('simulink/User-Defined Functions/MATLAB Function', blk);
chart = find(sfroot, '-isa', 'Stateflow.EMChart', 'Path', blk);
chart.Script = sprintf(code);
for k = 1:numel(params)
    d = chart.find('-isa', 'Stateflow.Data', 'Name', params{k});
    if isempty(d)
        % Parameters named only in the body get no data object from the parser; add it.
        d = Stateflow.Data(chart);
        d.Name = params{k};
    end
    d.Scope = 'Parameter';
end
for k = 1:size(outs, 1)
    d = chart.find('-isa', 'Stateflow.Data', 'Name', outs{k, 1});
    d.DataType = outs{k, 2};
end
end

function trace(s, pad, prologue)
% Application-mode trace hooks (SSS013): entry runs first and exit last in the rate subsystem.
% Reference: Req: SSS013, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
blocks = find_system(s, 'SearchDepth', 1, 'Type', 'block');
for k = 1:numel(blocks)
    % Virtual blocks (ports, Mux, Selector, Terminator) do not execute and reject a priority.
    virtualTypes = {'Inport', 'Outport', 'Mux', 'Demux', 'Selector', 'Terminator', 'Goto', 'From'};
    if ~strcmp(blocks{k}, s) && ~any(strcmp(get_param(blocks{k}, 'BlockType'), virtualTypes))
        set_param(blocks{k}, 'Priority', '50');
    end
end
enter = mlFcn(s, 'TraceEnter', sprintf('function f()\n%samTraceSet(%d, 1, AM_TRACE_MODE);', prologue, pad), ...
    {'AM_TRACE_MODE'}, {});
leave = mlFcn(s, 'TraceExit', sprintf('function f()\namTraceSet(%d, 0, AM_TRACE_MODE);', pad), ...
    {'AM_TRACE_MODE'}, {});
for c = {enter, leave}
    d = find(sfroot, '-isa', 'Stateflow.EMChart', 'Path', c{1});
    t = d.find('-isa', 'Stateflow.Data', 'Name', 'AM_TRACE_MODE');
    t.Tunable = false;
end
set_param(enter, 'Priority', '1');
set_param(leave, 'Priority', '100');
end

function meas(s, blk, port, name)
% Name an output after its Simulink.Signal and test-point it: an exported XCP measurement (SSS010).
ph = get_param([s '/' blk], 'PortHandles');
set_param(ph.Outport(port), 'Name', name, 'MustResolveToSignalObject', 'on', 'TestPoint', 'on');
end

function nameLine(s, blk, port, name)
% Name the line into a CAN Transmit block; the DBC generator names the frame after it.
ph = get_param([s '/' blk], 'PortHandles');
set_param(get_param(ph.Outport(port), 'Line'), 'Name', name);
end

function term(s, port)
% Terminate an output port that has no other destination, or end a status output.
name = ['T_' strrep(port, '/', '_')];
add_block('simulink/Sinks/Terminator', [s '/' name]);
add_line(s, port, [name '/1']);
end

function terms(s, ports)
for k = 1:numel(ports)
    term(s, ports{k});
end
end
