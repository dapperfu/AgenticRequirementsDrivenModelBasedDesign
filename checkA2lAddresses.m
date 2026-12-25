function report = checkA2lAddresses(a2lFile, elfFile, nmTool)
% Purpose: Prove every A2L MEASUREMENT and CHARACTERISTIC address equals its ELF symbol address
%   plus the SYMBOL_LINK offset, so a calibration tool reads and writes the variable it names.
% Rationale: IRS008 requires A2L addresses to match the flashed image; reading the symbol table
%   with llvm-nm checks the linked ELF itself rather than a map file or a build log.
% Assumptions: Every object carries SYMBOL_LINK "<symbol>" <offset>; addresses are hexadecimal.
% Constraints: Errors on the first missing symbol or address mismatch and lists them all.
% Reference: Req: IRS008, plans/20261224_233358_agenticmbd-path-a-model-and-library-patches.md
arguments
    a2lFile (1, :) char = 'AgenticMBD.a2l'
    elfFile (1, :) char = 'AgenticMBD.elf'
    nmTool (1, :) char = '/opt/e200-toolchain/bin/powerpc-unknown-eabi-llvm-nm'
end
symbols = elfSymbols(elfFile, nmTool);
objects = a2lObjects(fileread(a2lFile));
expected = zeros(numel(objects), 1);
found = false(numel(objects), 1);
for k = 1:numel(objects)
    if isKey(symbols, objects(k).symbol)
        found(k) = true;
        expected(k) = symbols(objects(k).symbol) + objects(k).offset;
    end
end
report = table({objects.name}', {objects.symbol}', [objects.address]', expected, found, ...
    'VariableNames', {'name', 'symbol', 'a2lAddress', 'elfAddress', 'found'});
bad = ~report.found | report.a2lAddress ~= report.elfAddress;
if any(bad)
    lines = compose('%s: A2L 0x%08X, ELF 0x%08X', string(report.name(bad)), ...
        report.a2lAddress(bad), report.elfAddress(bad));
    error('agenticMbd:a2l:address', '%d of %d A2L addresses do not match %s:\n%s', ...
        nnz(bad), height(report), elfFile, strjoin(lines, newline));
end
end

function symbols = elfSymbols(elfFile, nmTool)
% Map of symbol name to address from the ELF symbol table.
[status, out] = system(sprintf('"%s" --defined-only "%s"', nmTool, elfFile));
if status ~= 0
    error('agenticMbd:a2l:nm', 'llvm-nm failed on %s:\n%s', elfFile, out);
end
tokens = regexp(out, '(?m)^([0-9a-fA-F]+)\s+\S\s+(\S+)$', 'tokens');
tokens = vertcat(tokens{:});
symbols = containers.Map(tokens(:, 2), num2cell(hex2dec(tokens(:, 1))));
end

function objects = a2lObjects(text)
% Name, address, symbol and offset of every MEASUREMENT and CHARACTERISTIC.
blocks = regexp(text, '/begin (MEASUREMENT|CHARACTERISTIC)\s+(\S+)(.*?)/end \1', 'tokens');
objects = struct('name', {}, 'address', {}, 'symbol', {}, 'offset', {});
for k = 1:numel(blocks)
    [kind, name, body] = blocks{k}{:};
    if strcmp(kind, 'MEASUREMENT')
        address = regexp(body, 'ECU_ADDRESS\s+0x([0-9A-Fa-f]+)', 'tokens', 'once');
    else
        % CHARACTERISTIC: "long id" type address ...
        address = regexp(body, '^\s*"[^"]*"\s+\S+\s+0x([0-9A-Fa-f]+)', 'tokens', 'once');
    end
    link = regexp(body, 'SYMBOL_LINK\s+"([^"]+)"\s+(\d+)', 'tokens', 'once');
    if isempty(address) || isempty(link)
        error('agenticMbd:a2l:parse', 'A2L object %s has no address or SYMBOL_LINK.', name);
    end
    % One entry per A2L object; the count is not known before parsing.
    entry = struct('name', name, 'address', hex2dec(address{1}), 'symbol', link{1}, ...
        'offset', str2double(link{2}));
    objects(end + 1) = entry; %#ok<AGROW>
end
end
