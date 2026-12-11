// rea decompile_all
// name: FUN_00627dd0
// address: 0x627dd0
// body: available
// range: 0x627dd0-0x6280ab inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00627dd0(int *param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  int local_58;
  int local_4c;
  int local_3c;
  int local_30;
  int local_2c;
  int local_1c;
  int iStack_18;
  
  local_3c = 0x7fffffff;
  local_30 = 1;
  local_2c = 0;
  bVar2 = false;
  local_4c = param_3 + 0x18;
  if (local_4c <= param_3 + 0x2b) {
    local_1c = ((param_3 + 0x2b) - local_4c) + 1;
    do {
      iVar3 = FUN_0043ba4c(param_1,local_4c);
      iVar4 = FUN_0043ba4c(param_2,local_4c);
      iStack_18 = (**(code **)(*param_1 + 0x2c))();
      if (-1 < iStack_18 + -1) {
        iVar9 = 0;
        do {
          iVar6 = iVar9 * 3;
          uVar11 = (uint)*(byte *)(iVar3 + iVar6);
          uVar12 = (uint)*(byte *)(iVar3 + 1 + iVar6);
          uVar10 = (uint)*(byte *)(iVar3 + 2 + iVar6);
          uVar7 = (uint)*(byte *)(iVar4 + iVar6);
          uVar8 = (uint)*(byte *)(iVar4 + 1 + iVar6);
          uVar5 = (uint)*(byte *)(iVar4 + 2 + iVar6);
          if (uVar12 + uVar11 + uVar10 < uVar7 + uVar8 + uVar5) {
            iVar6 = (uVar7 + uVar8 + uVar5) - (uVar12 + uVar11 + uVar10);
            if (_DAT_006280ac <= ABS((float)(iVar6 - local_30) / (float)local_30)) {
              local_2c = 0;
              local_3c = 0x7fffffff;
              local_30 = iVar6;
            }
            else {
              local_2c = local_2c + 1;
              if (local_2c == 1) {
                DAT_0078d8cc = local_4c;
                DAT_0078d8c8 = iVar9;
                local_30 = iVar6;
              }
              else {
                local_30 = iVar6;
                if (0x32 < local_2c) break;
              }
            }
          }
          local_3c = FUN_0043da8c(local_3c,(uVar7 + uVar8 + uVar5) - (uVar10 + uVar12 + uVar11));
          iVar9 = iVar9 + 1;
          iStack_18 = iStack_18 + -1;
        } while (iStack_18 != 0);
      }
      if (0x32 < local_2c) break;
      local_4c = local_4c + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  iVar3 = local_3c + -0x18;
  if (DAT_0078d8cc <= DAT_0078d8cc + 0x77) {
    local_1c = ((DAT_0078d8cc + 0x77) - DAT_0078d8cc) + 1;
    local_58 = DAT_0078d8cc;
    do {
      iVar4 = FUN_0043ba4c(param_1,local_58);
      iVar9 = FUN_0043ba4c(param_2,local_58);
      iStack_18 = (**(code **)(*param_1 + 0x2c))();
      if (-1 < iStack_18 + -1) {
        iVar6 = 0;
        do {
          iVar1 = iVar6 * 3;
          uVar8 = (uint)*(byte *)(iVar9 + iVar1);
          uVar10 = (uint)*(byte *)(iVar9 + 1 + iVar1);
          uVar5 = (uint)*(byte *)(iVar9 + 2 + iVar1);
          uVar7 = (uint)*(byte *)(iVar4 + 1 + iVar1) + (uint)*(byte *)(iVar4 + iVar1) +
                  (uint)*(byte *)(iVar4 + 2 + iVar1);
          if ((uVar7 < uVar8 + uVar10 + uVar5) &&
             ((int)(uVar7 + iVar3) < (int)(uVar8 + uVar10 + uVar5))) {
            if (!bVar2) {
              bVar2 = true;
            }
            local_3c = FUN_0043db50(local_3c,(uVar8 + uVar10 + uVar5) - uVar7);
            iVar1 = iVar6 * 3;
            *(undefined1 *)(iVar4 + iVar1) = 0xff;
            *(undefined1 *)(iVar4 + 1 + iVar1) = 0;
            *(undefined1 *)(iVar4 + 2 + iVar1) = 0;
          }
          iVar6 = iVar6 + 1;
          iStack_18 = iStack_18 + -1;
        } while (iStack_18 != 0);
      }
      local_58 = local_58 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  return DAT_0078d8c8 + -5;
}

