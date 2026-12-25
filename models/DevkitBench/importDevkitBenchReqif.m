function importDevkitBenchReqif()
% Purpose: Import each ReqIF document as a referenced Requirements Toolbox set.
% Rationale: Referenced sets stay tied to the ReqIF files so later exports can refresh them.
% Assumptions: reqif/<stem>.reqif files already exist and keep UIDs as ReqIF.ForeignID.
% Constraints: Import is referenced. Sets are saved next to the ReqIF files under reqif/.
% Reference: plans/20261224_233845_reqif-simulink-traceability.md

root = fileparts(fileparts(fileparts(mfilename('fullpath'))));
reqifDir = fullfile(root, 'reqif');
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

slreq.clear();
for k = 1:numel(stems)
    stem = stems{k};
    reqifFile = fullfile(reqifDir, [stem '.reqif']);
    if ~isfile(reqifFile)
        error('importDevkitBenchReqif:MissingReqIF', 'Missing %s', reqifFile);
    end
    destFile = fullfile(reqifDir, [stem '.slreqx']);
    if isfile(destFile)
        delete(destFile);
    end
    [refCount, importedPath, reqSet] = slreq.import(reqifFile, ReqSet=stem, AsReference=true);
    if refCount < 1
        error('importDevkitBenchReqif:EmptyImport', 'No referenced requirements imported from %s', reqifFile);
    end
    save(reqSet, destFile);
    close(reqSet);
    if isfile(importedPath) && ~strcmp(importedPath, destFile)
        delete(importedPath);
    end
    leftover = fullfile(root, [stem '.slreqx']);
    if isfile(leftover)
        delete(leftover);
    end
    fprintf('Imported %d references from %s to %s\n', refCount, stem, destFile);
end
end
