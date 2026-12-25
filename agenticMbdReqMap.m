function map = agenticMbdReqMap()
% Purpose: Table of which requirements each AgenticMBD block implements, used to create the
%   Requirements Toolbox links.
% Rationale: Kept as data, apart from the linking program, so a new block or a changed allocation
%   is one row here. Patterns match the block path below the model root.
% Assumptions: Requirement IDs are the StrictDoc UIDs in reqif/AgenticMBD.reqif.
% Reference: plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
map = {
    '^(Adc0Config|Adc1Config)$', {'SRS007', 'SDD001', 'IRS001'}
    '^Can0Config$', {'IRS003', 'SRS009'}
    '^Can1Config$', {'IRS005', 'SRS008'}
    '^ClockConfig$', {'SRS001', 'SDD006'}
    '^Etimer0Config$', {'SRS007', 'SDD001', 'SDD002'}
    '^UartConfig$', {'IRS006', 'IRS001', 'SRS008'}
    '^Rate\d+ms_[A-Za-z]+$', {'SDD004', 'SSS007', 'SRS013'}
    '^Rt', {'SSS006', 'SDD004'}
    '/AliveCounter$', {'SSS012', 'SRS017'}
    '/Trace(Enter|Exit)$', {'SSS013', 'SRS014', 'SDD003'}
    '/(Prof\d|ProfileSplit)$', {'SRS013', 'IRS011'}
    '/PitExperiment$', {'SRS007'}
    '/ResetCause$', {'IRS011', 'SRS017'}
    '/(Watchdog|WatchdogHealth)$', {'SSS012', 'SRS017'}
    '/Heartbeat(Counter|Tx)$', {'IRS004', 'SRS010', 'IRS009'}
    '/(SlowModel|FastModel|Kalman)$', {'SSS008', 'SRS015'}
    '/(SlowTiming|StmStart|StmEnd)$', {'SRS013', 'IRS011'}
    '/(GpioIn\d|GpioUnpack)$', {'SRS007', 'SDD001', 'IRS001'}
    '/(GpioOut\d|GpioPack)$', {'SRS007', 'SDD001', 'IRS012'}
    '/(Pwm\d|PwmCal)$', {'SRS006', 'IRS012'}
    '/(RgbControl|Sw1|Sw2)$', {'SRS016', 'SSS009'}
    '/(AdcExt\d|Pot)$', {'SRS007', 'SRS015', 'IRS011'}
    '/PotBuffer$', {'SSS006', 'SSS008'}
    '/(Led(Red|Green|Blue)|SoftPwm(Red|Green|Blue))$', {'SSS009', 'SRS016'}
    '/XcpCan$', {'IRS003', 'IRS007', 'SRS009', 'SRS011', 'SRS012'}
    '/Can1(Logic|Rx|Tx)$', {'IRS005', 'SRS008', 'IRS009'}
    '/(Cap\d|CaptureCalc)$', {'SRS007', 'IRS011'}
    '/(Compare\d|CompareCal)$', {'SRS007', 'SDD002', 'IRS012'}
    '/Uart(Logic|Rx|Tx)$', {'IRS006', 'SRS008'}
    };
end
