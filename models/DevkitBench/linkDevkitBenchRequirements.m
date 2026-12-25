function linkDevkitBenchRequirements()
% Purpose: Create Implement links from every named DevkitBench block to a mapped requirement.
% Rationale: Requirements Toolbox needs one Implement link per named block before the trace report.
% Assumptions: Referenced slreqx sets are already imported under reqif/. DevkitBench.slx exists.
% Constraints: Skip Terminators, Constants, Unit Delays, ports, and hidden MATLAB Function children.
% Reference: plans/20261224_233845_reqif-simulink-traceability.md

modelDir = fileparts(mfilename('fullpath'));
root = fileparts(fileparts(modelDir));
reqifDir = fullfile(root, 'reqif');
modelName = 'DevkitBench';
modelFile = fullfile(modelDir, [modelName '.slx']);
if ~isfile(modelFile)
    error('linkDevkitBenchRequirements:MissingModel', 'Missing %s', modelFile);
end

addpath(fullfile(root, 'third-party', 'simulink_DEVKIT-MPC5744P'));
addpath(modelDir);
slreq.clear();
loadRequirementSets(reqifDir);
if bdIsLoaded(modelName)
    close_system(modelName, 0);
end
load_system(modelName);

primaryMap = primaryRequirementMap();
hardwareMap = hardwareRequirementMap();
namedBlocks = collectNamedBlocks(modelName);
unmapped = {};
missingInventory = setdiff(primaryMap.keys, namedBlocks);
if ~isempty(missingInventory)
    error('linkDevkitBenchRequirements:MissingBlock', ...
        'Mapped block is missing from the model: %s', strjoin(missingInventory, ', '));
end
for k = 1:numel(namedBlocks)
    blockPath = namedBlocks{k};
    if ~isKey(primaryMap, blockPath)
        unmapped{end + 1} = blockPath; %#ok<AGROW> % Named-block count is not known until the model is scanned.
    end
end
if ~isempty(unmapped)
    error('linkDevkitBenchRequirements:UnmappedBlock', ...
        'Named block has no requirement mapping: %s', strjoin(unmapped, ', '));
end

clearExistingLinks(modelName);
for k = 1:numel(namedBlocks)
    blockPath = namedBlocks{k};
    createImplementLink(blockPath, primaryMap(blockPath));
    if isKey(hardwareMap, blockPath) && ~strcmp(hardwareMap(blockPath), primaryMap(blockPath))
        createImplementLink(blockPath, hardwareMap(blockPath));
    end
end

slreq.saveAll();
close_system(modelName, 0);
fprintf('Created Implement links for %d named blocks\n', numel(namedBlocks));
end

function loadRequirementSets(reqifDir)
stems = {
    'OCD001'
    'SRS001'
    'IRS001'
    'SSS001'
    'SDD001'
    'TP001'
    'TD001'
    'TD002'
    'TD003'
    'TD004'
    'SRS-001_dual_path_system'
    'SRS-002_hardware_capability'
    'SRS-003_hellotick_examples'
    'SSS-001_libraries_packaging_sil'
    'SSS-003_xcp_calibration_measurement'
    'TP-001_verification_plan'
    };
for k = 1:numel(stems)
    slreqxFile = fullfile(reqifDir, [stems{k} '.slreqx']);
    if ~isfile(slreqxFile)
        error('linkDevkitBenchRequirements:MissingSet', 'Missing %s', slreqxFile);
    end
    slreq.load(slreqxFile);
end
end

function namedBlocks = collectNamedBlocks(modelName)
namedBlocks = {modelName};
blocks = find_system(modelName, 'LookUnderMasks', 'all', 'FollowLinks', 'on', 'Type', 'Block');
for k = 1:numel(blocks)
    blockPath = blocks{k};
    if skipBlock(blockPath)
        continue
    end
    namedBlocks{end + 1} = blockPath; %#ok<AGROW> % Named-block count is not known until the model is scanned.
end
end

function tf = skipBlock(blockPath)
blockType = get_param(blockPath, 'BlockType');
blockName = strtrim(get_param(blockPath, 'Name'));
skipTypes = {'Terminator', 'Constant', 'UnitDelay', 'Inport', 'Outport', 'Ground', 'Demux'};
if any(strcmp(blockType, skipTypes))
    tf = true;
    return
end
if startsWith(get_param(blockPath, 'Name'), ' ')
    tf = true;
    return
end
parentPath = get_param(blockPath, 'Parent');
if ~isempty(parentPath) && ~strcmp(parentPath, bdroot(blockPath))
    parentType = get_param(parentPath, 'BlockType');
    if strcmp(parentType, 'SubSystem') && strcmp(blockType, 'S-Function') && strcmp(blockName, 'SFunction')
        tf = true;
        return
    end
end
tf = false;
end

function primaryMap = primaryRequirementMap()
primaryMap = containers.Map('KeyType', 'char', 'ValueType', 'char');
primaryMap('DevkitBench') = 'SDD006';
primaryMap('DevkitBench/ClockConfig') = 'HW-12-2';
primaryMap('DevkitBench/Adc0Config') = 'HW-03';
primaryMap('DevkitBench/Adc1Config') = 'HW-03';
primaryMap('DevkitBench/Can0Config') = 'HW-06-1';
primaryMap('DevkitBench/Can1Config') = 'HW-06-1';
primaryMap('DevkitBench/UartConfig') = 'HW-07-1';
primaryMap('DevkitBench/Etimer0Config') = 'HW-05';
primaryMap('DevkitBench/Etimer2Config') = 'HW-05';
primaryMap('DevkitBench/XcpCan') = 'IRS003';
primaryMap('DevkitBench/Adc1ms') = 'SDD004';
primaryMap('DevkitBench/Adc1ms/Pot') = 'SDD001';
primaryMap('DevkitBench/Adc1ms/AdcExt0') = 'SDD001';
primaryMap('DevkitBench/Adc1ms/AdcExt1') = 'SDD001';
primaryMap('DevkitBench/Adc1ms/PackAdc') = 'IRS011';
primaryMap('DevkitBench/Fast5ms') = 'SSS008';
primaryMap('DevkitBench/Fast5ms/IirPid') = 'SSS008';
primaryMap('DevkitBench/Control10ms') = 'SDD004';
primaryMap('DevkitBench/Control10ms/Clamp') = 'IRS012';
primaryMap('DevkitBench/Control10ms/RgbGpio') = 'SSS009';
primaryMap('DevkitBench/Control10ms/Kalman') = 'SSS008';
primaryMap('DevkitBench/Control10ms/Healthy') = 'SSS012';
primaryMap('DevkitBench/Control10ms/Watchdog') = 'SSS012';
primaryMap('DevkitBench/Periph20ms') = 'SDD004';
primaryMap('DevkitBench/Periph20ms/Cap0') = 'SDD001';
primaryMap('DevkitBench/Periph20ms/Cap1') = 'SDD001';
primaryMap('DevkitBench/Periph20ms/CaptureHz') = 'SDD001';
primaryMap('DevkitBench/Periph20ms/Compare0') = 'SDD002';
primaryMap('DevkitBench/Periph20ms/Compare1') = 'SDD002';
primaryMap('DevkitBench/Periph20ms/Can1Tx') = 'IRS005';
primaryMap('DevkitBench/Periph20ms/Can1Rx') = 'IRS005';
primaryMap('DevkitBench/Periph20ms/Can1Pack') = 'IRS005';
primaryMap('DevkitBench/Periph20ms/Can1Count') = 'IRS005';
primaryMap('DevkitBench/Periph20ms/UartTx') = 'IRS006';
primaryMap('DevkitBench/Periph20ms/UartRx') = 'IRS006';
primaryMap('DevkitBench/Periph20ms/UartPack') = 'IRS006';
primaryMap('DevkitBench/Periph20ms/UartCount') = 'IRS006';
primaryMap('DevkitBench/Slow100ms') = 'SSS008';
primaryMap('DevkitBench/Slow100ms/SlowAlg') = 'SSS008';
primaryMap('DevkitBench/Slow100ms/Heartbeat') = 'IRS004';
primaryMap('DevkitBench/Slow100ms/HbTx') = 'IRS004';
primaryMap('DevkitBench/Diag1000ms') = 'SDD004';
primaryMap('DevkitBench/Diag1000ms/Stm') = 'SDD001';
primaryMap('DevkitBench/Diag1000ms/Pit') = 'SDD001';
primaryMap('DevkitBench/Diag1000ms/ResetCause') = 'SDD001';
primaryMap('DevkitBench/Diag1000ms/Timing') = 'IRS011';
primaryMap('DevkitBench/TraceAdc') = 'SDD003';
primaryMap('DevkitBench/TraceControl') = 'SDD003';
primaryMap('DevkitBench/TraceSlow') = 'SDD003';
primaryMap('DevkitBench/TraceXcp') = 'SDD003';
primaryMap('DevkitBench/TraceAdcToggle') = 'SDD003';
primaryMap('DevkitBench/TraceControlToggle') = 'SDD003';
primaryMap('DevkitBench/TraceSlowToggle') = 'SDD003';
primaryMap('DevkitBench/TraceXcpToggle') = 'SDD003';
for k = 0:3
    primaryMap(sprintf('DevkitBench/Control10ms/Duty%d', k)) = 'IRS012';
    primaryMap(sprintf('DevkitBench/Control10ms/Pwm%d', k)) = 'IRS012';
    primaryMap(sprintf('DevkitBench/Control10ms/GpioIn%d', k)) = 'SDD001';
    primaryMap(sprintf('DevkitBench/Control10ms/GpioOut%d', k)) = 'SDD001';
end
primaryMap('DevkitBench/Control10ms/LedR') = 'SSS009';
primaryMap('DevkitBench/Control10ms/LedG') = 'SSS009';
primaryMap('DevkitBench/Control10ms/LedB') = 'SSS009';
primaryMap('DevkitBench/Control10ms/Sw1') = 'SSS009';
primaryMap('DevkitBench/Control10ms/Sw2') = 'SSS009';
end

function hardwareMap = hardwareRequirementMap()
hardwareMap = containers.Map('KeyType', 'char', 'ValueType', 'char');
hardwareMap('DevkitBench/Adc0Config') = 'HW-03';
hardwareMap('DevkitBench/Adc1Config') = 'HW-03';
hardwareMap('DevkitBench/Can0Config') = 'HW-06';
hardwareMap('DevkitBench/Can1Config') = 'HW-06';
hardwareMap('DevkitBench/UartConfig') = 'HW-07';
hardwareMap('DevkitBench/Etimer0Config') = 'HW-05';
hardwareMap('DevkitBench/Etimer2Config') = 'HW-05';
hardwareMap('DevkitBench/XcpCan') = 'XCP-012';
hardwareMap('DevkitBench/Adc1ms/Pot') = 'HW-02';
hardwareMap('DevkitBench/Adc1ms/AdcExt0') = 'HW-03';
hardwareMap('DevkitBench/Adc1ms/AdcExt1') = 'HW-03';
hardwareMap('DevkitBench/Control10ms/Watchdog') = 'HW-13';
hardwareMap('DevkitBench/Periph20ms/Cap0') = 'HW-05';
hardwareMap('DevkitBench/Periph20ms/Cap1') = 'HW-05';
hardwareMap('DevkitBench/Periph20ms/Compare0') = 'HW-05';
hardwareMap('DevkitBench/Periph20ms/Compare1') = 'HW-05';
hardwareMap('DevkitBench/Periph20ms/Can1Tx') = 'HW-06';
hardwareMap('DevkitBench/Periph20ms/Can1Rx') = 'HW-06';
hardwareMap('DevkitBench/Periph20ms/UartTx') = 'HW-07';
hardwareMap('DevkitBench/Periph20ms/UartRx') = 'HW-07';
hardwareMap('DevkitBench/Diag1000ms/Stm') = 'HW-05';
hardwareMap('DevkitBench/Diag1000ms/Pit') = 'HW-05';
hardwareMap('DevkitBench/TraceAdc') = 'HW-01';
hardwareMap('DevkitBench/TraceControl') = 'HW-01';
hardwareMap('DevkitBench/TraceSlow') = 'HW-01';
hardwareMap('DevkitBench/TraceXcp') = 'HW-01';
for k = 0:3
    hardwareMap(sprintf('DevkitBench/Control10ms/Pwm%d', k)) = 'HW-04';
    hardwareMap(sprintf('DevkitBench/Control10ms/GpioIn%d', k)) = 'HW-01';
    hardwareMap(sprintf('DevkitBench/Control10ms/GpioOut%d', k)) = 'HW-01';
end
hardwareMap('DevkitBench/Control10ms/LedR') = 'HW-02';
hardwareMap('DevkitBench/Control10ms/LedG') = 'HW-02';
hardwareMap('DevkitBench/Control10ms/LedB') = 'HW-02';
hardwareMap('DevkitBench/Control10ms/Sw1') = 'HW-02';
hardwareMap('DevkitBench/Control10ms/Sw2') = 'HW-02';
end

function createImplementLink(blockPath, uid)
req = findRequirement(uid);
lnk = slreq.createLink(blockPath, req);
lnk.Type = 'Implement';
end

function req = findRequirement(uid)
refs = slreq.find('Type', 'Reference', 'CustomId', uid);
if isempty(refs)
    refs = slreq.find('Type', 'Reference', 'Id', uid);
end
if isempty(refs)
    error('linkDevkitBenchRequirements:MissingRequirement', 'Requirement %s was not imported', uid);
end
req = refs(1);
end

function clearExistingLinks(modelName)
linkSets = slreq.find('Type', 'LinkSet');
for k = 1:numel(linkSets)
    artifact = linkSets(k).Artifact;
    if contains(artifact, modelName)
        links = linkSets(k).getLinks();
        for n = 1:numel(links)
            links(n).delete();
        end
    end
end
end
