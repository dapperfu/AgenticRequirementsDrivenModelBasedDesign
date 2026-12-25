function devkitBenchInit()
% Purpose: Define DevkitBench sample times, IRS012 calibrations, and IRS011 measurements.
% Rationale: The model names these objects. Exported globals give each one a C symbol for XCP.
% Assumptions: Called from the model PreLoadFcn and from the generator.
% Constraints: Sample times are plain doubles. Calibrations and measurements use ExportedGlobal.
% Reference: plans/20261224_231828_devkitbench-path-a-firmware.md
% Reference: Req: IRS011, plans/20261224_231828_devkitbench-path-a-firmware.md
% Reference: Req: IRS012, plans/20261224_231828_devkitbench-path-a-firmware.md

assignin('base', 'Ts1ms', 0.001);
assignin('base', 'Ts5ms', 0.005);
assignin('base', 'Ts10ms', 0.01);
assignin('base', 'Ts20ms', 0.02);
assignin('base', 'Ts100ms', 0.1);
assignin('base', 'Ts1000ms', 1);

params = {
    'rgb_mode', uint8(0), 'uint8', 0, 2, 'RGB mode 0 calibrated, 1 POT, 2 heartbeat'
    'rgb_r', uint8(32), 'uint8', 0, 255, 'RGB red intensity 0-255'
    'rgb_g', uint8(0), 'uint8', 0, 255, 'RGB green intensity 0-255'
    'rgb_b', uint8(0), 'uint8', 0, 255, 'RGB blue intensity 0-255'
    'pwm', uint16([100; 250; 500; 750]), 'uint16', 0, 1000, 'FlexPWM duty permille'
    'pwm_hz', uint32([1000; 2000; 3000; 4000]), 'uint32', 1, 20000, 'FlexPWM frequency Hz'
    'compare_hz', uint32([100; 200]), 'uint32', 1, 20000, 'Compare frequency Hz, compile-time PWM'
    'gpio_out', uint8(0), 'uint8', 0, 15, 'GPIO output bitmask'
    'gain', single(1), 'single', 0, 10, 'Fast-model gain'
    'workload', uint32(64), 'uint32', 0, 256, 'Slow-model iteration count'
    };
for k = 1:size(params, 1)
    p = Simulink.Parameter(params{k, 2});
    p.DataType = params{k, 3};
    p.Min = params{k, 4};
    p.Max = params{k, 5};
    p.Description = params{k, 6};
    p.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', params{k, 1}, p);
end

signals = {
    'heartbeat', 'uint8', [1 1], 'Heartbeat counter, CAN 0x100 DLC 1'
    'pot_raw', 'uint16', [1 1], 'Onboard potentiometer ADC counts'
    'adc_ext', 'uint16', [2 1], 'External ADC0 channel 1 and 14 counts'
    'gpio_in', 'uint8', [1 1], 'GPIO input bitmask'
    'capture_hz', 'uint32', [2 1], 'Capture frequency from period'
    'capture_permille', 'uint32', [2 1], 'Capture duty permille, library reports period only'
    'algorithm_out', 'single', [1 1], 'Fast-model output'
    'slow_acc', 'single', [1 1], 'Slow-model accumulator, keeps workload live'
    'slow_ticks', 'uint32', [1 1], 'Slow-model step count'
    'slow_max_ticks', 'uint32', [1 1], 'Slow-model maximum STM ticks'
    'slow_overruns', 'uint32', [1 1], 'Slow-model deadline misses'
    'can1_rx_count', 'uint32', [1 1], 'FlexCAN1 receive count'
    'uart_rx_count', 'uint32', [1 1], 'UART receive byte count'
    'task_response_us', 'uint32', [6 1], 'Per-rate last response time'
    'task_max_us', 'uint32', [6 1], 'Per-rate maximum response time'
    'task_deadline_miss', 'uint32', [6 1], 'Per-rate deadline miss count'
    'task_jitter_us', 'int32', [6 1], 'Per-rate jitter'
    'task_cpu_utilization', 'single', [6 1], 'Per-rate CPU percent'
    'task_stack_high_water', 'uint32', [6 1], 'Per-rate stack high-water bytes'
    };
for k = 1:size(signals, 1)
    s = Simulink.Signal;
    s.DataType = signals{k, 2};
    s.Dimensions = signals{k, 3};
    s.Complexity = 'real';
    s.Description = signals{k, 4};
    s.CoderInfo.StorageClass = 'ExportedGlobal';
    assignin('base', signals{k, 1}, s);
end
end
