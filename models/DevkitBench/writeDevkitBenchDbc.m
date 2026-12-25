function file = writeDevkitBenchDbc(file)
% Purpose: Write DevkitBench.dbc for heartbeat, FlexCAN1, and XCP CAN IDs.
% Rationale: Library dbcGenerator cannot emit heartbeat DLC 1 from the 8-byte transmit input.
% Assumptions: Classical CAN, 11-bit IDs, Intel signals, node DK5744P.
% Constraints: IDs and DLC follow IRS004, IRS005, and IRS009.
% Reference: plans/20261224_231828_devkitbench-path-a-firmware.md
% Reference: Req: SRS004, plans/20261224_231828_devkitbench-path-a-firmware.md
% Reference: Req: IRS009, plans/20261224_231828_devkitbench-path-a-firmware.md
arguments
    file (1, :) char = fullfile(fileparts(mfilename('fullpath')), 'DevkitBench.dbc')
end
node = 'DK5744P';
lines = {
    'VERSION ""'
    ''
    'NS_ :'
    '    CM_'
    '    SIG_VALTYPE_'
    ''
    'BS_:'
    ''
    ['BU_: ' node]
    ''
    'BO_ 256 heartbeatData: 1 DK5744P'
    ' SG_ heartbeat : 0|8@1+ (1,0) [0|255] "" Vector__XXX'
    ''
    'BO_ 512 can1TxData: 8 DK5744P'
    ' SG_ can1TxData_0 : 0|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1TxData_1 : 8|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1TxData_2 : 16|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1TxData_3 : 24|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1TxData_4 : 32|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1TxData_5 : 40|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1TxData_6 : 48|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1TxData_7 : 56|8@1+ (1,0) [0|255] "" Vector__XXX'
    ''
    'BO_ 513 can1RxData: 8 DK5744P'
    ' SG_ can1RxData_0 : 0|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1RxData_1 : 8|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1RxData_2 : 16|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1RxData_3 : 24|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1RxData_4 : 32|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1RxData_5 : 40|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1RxData_6 : 48|8@1+ (1,0) [0|255] "" Vector__XXX'
    ' SG_ can1RxData_7 : 56|8@1+ (1,0) [0|255] "" Vector__XXX'
    ''
    'BO_ 1365 xcpCro: 8 DK5744P'
    ' SG_ xcpCroData : 0|64@1+ (1,0) [0|0] "" Vector__XXX'
    ''
    'BO_ 1366 xcpDto: 8 DK5744P'
    ' SG_ xcpDtoData : 0|64@1+ (1,0) [0|0] "" Vector__XXX'
    ''
    'CM_ "DevkitBench CAN map. Heartbeat 0x100 DLC 1, FlexCAN1 0x200/0x201, XCP CRO 0x555, DTO 0x556.";'
    'CM_ BO_ 256 "Heartbeat counter on FlexCAN_0, 100 ms, DLC 1.";'
    'CM_ BO_ 512 "FlexCAN1 application transmit, DLC 8.";'
    'CM_ BO_ 513 "FlexCAN1 application receive, DLC 8.";'
    'CM_ BO_ 1365 "XCP CRO 0x555.";'
    'CM_ BO_ 1366 "XCP CRM/DTO 0x556.";'
    ''
    };
fid = fopen(file, 'w');
if fid < 0
    error('DevkitBench:dbc:write', 'Cannot write %s.', file);
end
closer = onCleanup(@() fclose(fid));
fwrite(fid, strjoin(lines, newline));
end
