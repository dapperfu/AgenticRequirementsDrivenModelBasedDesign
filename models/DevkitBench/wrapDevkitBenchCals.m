function wrapDevkitBenchCals()
% Purpose: Mark DevkitBench IRS012 data-store calibrations as XCP_CAL and rebuild the A2L.
% Rationale: Path A wraps Simulink.Parameter objects only. Clamp write-back uses exported data stores, which otherwise drop out of the A2L.
% Assumptions: slbuild has already written DevkitBench.c, the makefile, and DevkitBench.elf.
% Constraints: Library sources stay read-only. Only the application generated C is wrapped.
% Reference: plans/20261225_110341_devkitbench-sil-pytest.md
% Reference: Req: IRS012, plans/20261225_110341_devkitbench-sil-pytest.md
here = fileparts(mfilename('fullpath'));
src = fullfile(here, 'DevkitBench_dk5744p_tlc_rtw', 'DevkitBench.c');
text = fileread(src);
cals = {'gain', 'compare_hz', 'pwm_hz', 'workload', 'pwm', 'gpio_out', ...
    'rgb_b', 'rgb_g', 'rgb_mode', 'rgb_r'};
for k = 1:numel(cals)
    text = wrapCal(text, cals{k});
end
if ~contains(text, '#include "xcp.h"')
    text = strrep(text, '#include "DevkitBench.h"', sprintf('#include "DevkitBench.h"\n#include "xcp.h"'));
end
fid = fopen(src, 'w');
fwrite(fid, text);
fclose(fid);
mk = fullfile(here, 'DevkitBench_dk5744p_tlc_rtw');
[status, out] = system(sprintf('make -C "%s" -f DevkitBench.mk', mk));
disp(out);
if status ~= 0
    error('wrapDevkitBenchCals:make', 'Rebuild after XCP_CAL wrap failed.');
end
applyIrs012Limits(fullfile(here, 'DevkitBench.a2l'));
end

function applyIrs012Limits(a2l)
% Purpose: Put IRS012 calibration ranges on the A2L CHARACTERISTIC records.
% Reference: Req: IRS012, plans/20261225_110341_devkitbench-sil-pytest.md
text = fileread(a2l);
limits = {
    'gain', '0', '10'
    'compare_hz', '1', '20000'
    'pwm_hz', '1', '20000'
    'workload', '0', '256'
    'pwm', '0', '1000'
    'gpio_out', '0', '15'
    'rgb_b', '0', '255'
    'rgb_g', '0', '255'
    'rgb_mode', '0', '2'
    'rgb_r', '0', '255'
    };
for k = 1:size(limits, 1)
    name = limits{k, 1};
    pat = ['(/begin CHARACTERISTIC ' name ' "[^"]*" \w+ 0x[0-9A-Fa-f]+ \w+ 0 NO_COMPU_METHOD )[^ \n]+ [^ \n]+'];
    text = regexprep(text, pat, ['$1' limits{k, 2} ' ' limits{k, 3}], 'once');
end
fid = fopen(a2l, 'w');
fwrite(fid, text);
fclose(fid);
end

function text = wrapCal(text, name)
% Wrap one exported data-store definition as an XCP calibration record.
if contains(text, ['XCP_CAL(' name ')'])
    return
end
macro = sprintf('XCP_CAL(%s)', name);
plain = ['(?m)^(?!extern\b)([A-Za-z_]\w*(?:[ \t]+[A-Za-z_]\w*)*[ \t]+)' name '[ \t]*;'];
[s, e] = regexp(text, plain, 'once');
if ~isempty(s)
    def = text(s:e);
    type = regexprep(def, ['[ \t]*' name '[ \t]*;$'], '');
    text = [text(1:s - 1) type ' ' macro ';' text(e + 1:end)];
    return
end
other = ['(?m)^(?!extern\b)[A-Za-z_]\w*(?:[ \t]+[A-Za-z_]\w*)*[ \t]+' name '[ \t]*[=\[]'];
s = regexp(text, other, 'once');
if ~isempty(s)
    record = sprintf('extern __typeof__(%s) %s;\n', name, macro);
    text = [text(1:s - 1) record text(s:end)];
end
end
