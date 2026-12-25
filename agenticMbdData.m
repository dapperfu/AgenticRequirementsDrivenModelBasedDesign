function agenticMbdData()
% Purpose: Define the AgenticMBD XCP calibrations (IRS012) and measurements (IRS011) and the build
%   settings in the base workspace, where the model's PreLoadFcn finds them.
% Rationale: SSS010 needs exported storage for A2L generation; Simulink.Parameter and
%   Simulink.Signal with ExportedGlobal storage are what the DEVKIT target wraps as XCP_CAL and
%   XCP_MEAS. Min and Max of each calibration are the IRS012 ranges, which the library turns into
%   the XCP write range table (IRS007) and the model also clamps at task release (SSS006).
% Assumptions: Run before the model loads (PreLoadFcn) and before buildAgenticMbd.
% Reference: Req: IRS011, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: IRS012, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
% Reference: Req: SSS010, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md

% IRS012 calibrations: name, data type, default, min, max.
cals = {
    'rgb_mode',   'uint8',  0,                      0, 2
    'rgb_r',      'uint8',  32,                     0, 255
    'rgb_g',      'uint8',  0,                      0, 255
    'rgb_b',      'uint8',  0,                      0, 255
    'pwm',        'uint16', [100 250 500 750],      0, 1000
    'pwm_hz',     'uint32', [1000 2000 3000 4000],  1, 20000
    'compare_hz', 'uint32', [100 200],              1, 20000
    'gpio_out',   'uint8',  0,                      0, 15
    'gain',       'single', 1,                      0, 10
    'workload',   'uint32', 64,                     0, 256
    'cal_pot_override',    'single', 0,             0, 1
    'cal_pot_override_en', 'uint8',  0,             0, 1
    'cal_stall_task',      'uint8',  0,             0, 5
    'cal_can1_tx_request', 'uint8',  0,             0, 255
    };
for k = 1:size(cals, 1)
    p = Simulink.Parameter(cast(cals{k, 3}, cals{k, 2}));
    p.DataType = cals{k, 2};
    p.Min = cals{k, 4};
    p.Max = cals{k, 5};
    p.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', cals{k, 1}, p);
end

% IRS011 measurements (plus reset_cause and rgb_active for SSS012 and SRS016): name, type, width.
% The rows from pot_norm on are the SIL verification observables of docs/design (SIL-08, SIL-10,
% SIL-12, SIL-24..31); cal_pot_override* and cal_stall_task above are its stimulus calibrations.
% Reference: Req: SRS018, plans/20261225_094930_sil-test-failure-fixes.md
taskCount = 7;   % six model rates and the background (XCP) task
meas = {
    'heartbeat',             'uint8',  1
    'pot_raw',               'uint16', 1
    'adc_ext',               'uint16', 2
    'gpio_in',               'uint8',  1
    'capture_hz',            'uint32', 2
    'capture_permille',      'uint32', 2
    'algorithm_out',         'single', 1
    'kalman_est',            'single', 1
    'fft_peak_bin',          'uint32', 1
    'slow_ticks',            'uint32', 1
    'slow_max_ticks',        'uint32', 1
    'slow_overruns',         'uint32', 1
    'can1_rx_count',         'uint32', 1
    'uart_rx_count',         'uint32', 1
    'reset_cause',           'uint32', 1
    'rgb_active',            'uint8',  1
    'task_response_us',      'uint32', taskCount
    'task_max_us',           'uint32', taskCount
    'task_deadline_miss',    'uint32', taskCount
    'task_jitter_us',        'uint32', taskCount
    'task_cpu_utilization',  'uint32', taskCount
    'task_stack_high_water', 'uint32', taskCount
    'pot_norm',              'single', 1
    'rgb_out',               'uint8',  3
    'alg_iir_out',           'single', 1
    'alg_solver_out',        'single', 1
    'stm_now',            'uint32', 1
    'capture_valid',         'uint8',  2
    'can1_tx_count',         'uint32', 1
    'can1_rx_overflow',      'uint32', 1
    'can1_tx_oneshot_count', 'uint32', 1
    'wdg_service_count',     'uint32', 1
    'init_done',             'uint8',  1
    };
for k = 1:size(meas, 1)
    s = Simulink.Signal;
    s.DataType = meas{k, 2};
    s.Dimensions = meas{k, 3};
    s.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', meas{k, 1}, s);
end

% Build constants (not XCP objects): trace mode 0 disabled, 1 application, 2 scheduler (SSS013);
% watchdog timeout in ms (SRS017, provisional per user decision).
assignin('base', 'AM_TRACE_MODE', 1);
assignin('base', 'AM_WDG_TIMEOUT_MS', 2000);
end
