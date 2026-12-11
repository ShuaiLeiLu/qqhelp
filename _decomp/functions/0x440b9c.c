// rea decompile_all
// name: FUN_00440b9c
// address: 0x440b9c
// body: available
// range: 0x440b9c-0x440d81 inclusive
// range: 0x440db5-0x440dd8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x440bbe (push 0x440dd9 followed by fs-segment stack chaining); handler 0x440dd9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x440bf0 (push 0x440d93 followed by fs-segment stack chaining); handler 0x440d93 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x440c58 (push 0x440d82 followed by fs-segment stack chaining); handler 0x440d82 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00440b9c(int param_1)

{
  LPBYTE pBVar1;
  BOOL BVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  DWORD DVar5;
  uint Level;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined1 *puVar8;
  undefined4 uStack_68;
  undefined1 *puStack_64;
  undefined1 *puStack_60;
  undefined4 local_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 local_44;
  undefined1 local_40;
  char *local_3c;
  undefined1 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  byte local_25;
  DWORD local_24;
  DWORD local_20;
  LPBYTE local_1c;
  LPBYTE local_18;
  char *local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
  puVar8 = (undefined1 *)((int)register0x00000010 + -4);
  local_30 = 0;
  local_34 = 0;
  local_2c = 0;
  puStack_58 = &LAB_00440dd9;
  local_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_5c;
  local_8 = param_1;
  if (*(int *)(param_1 + 0x10) == 0) {
    puStack_60 = (undefined1 *)0x440bda;
    local_c = FUN_0040437c(PTR_PTR_00426744,1);
    *(undefined4 *)(local_8 + 0x10) = local_c;
    puStack_64 = &LAB_00440d93;
    uStack_68 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_68;
    if (*(int *)PTR_DAT_0078773c == 2) {
      DVar5 = 6;
      local_25 = 4;
    }
    else {
      DVar5 = 2;
      local_25 = 5;
    }
    local_20 = 0;
    Level = (uint)local_25;
    puStack_60 = (undefined1 *)((int)register0x00000010 + -4);
    EnumPrintersA(DVar5,(LPSTR)0x0,Level,(LPBYTE)0x0,0,&local_20,&local_24);
    if (local_20 == 0) {
      *in_FS_OFFSET = uStack_68;
    }
    else {
      local_18 = (LPBYTE)FUN_00402ee0(local_20);
      uVar7 = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)register0x00000010 + -0x74;
      BVar2 = EnumPrintersA(DVar5,(LPSTR)0x0,Level,local_18,local_20,&local_20,&local_24);
      if (BVar2 != 0) {
        local_1c = local_18;
        if (-1 < (int)(local_24 - 1)) {
          DVar5 = local_24;
          do {
            pBVar1 = local_1c;
            if (local_25 == 4) {
              uVar4 = *(undefined4 *)local_1c;
              uVar3 = FUN_004402ac(PTR_DAT_0044022c,1,0,0,uVar4);
              FUN_004054d4(&local_2c,uVar4);
              (**(code **)(**(int **)(local_8 + 0x10) + 0x3c))
                        (*(int **)(local_8 + 0x10),local_2c,uVar3);
              local_1c = local_1c + 0xc;
            }
            else {
              local_10 = *(undefined4 *)(local_1c + 4);
              local_14 = (char *)FUN_004401a0(&local_10);
              while (*local_14 != '\0') {
                uVar4 = FUN_004402ac(PTR_DAT_0044022c,1,0,local_14,*(undefined4 *)pBVar1);
                puVar6 = &local_30;
                FUN_004077e0(PTR_PTR_00786774,&local_34);
                local_44 = *(undefined4 *)pBVar1;
                local_40 = 6;
                local_3c = local_14;
                local_38 = 6;
                FUN_0040e878(local_34,&local_44,1,puVar6);
                (**(code **)(**(int **)(local_8 + 0x10) + 0x3c))
                          (*(int **)(local_8 + 0x10),local_30,uVar4);
                local_14 = (char *)FUN_004401a0(&local_10);
              }
              local_1c = local_1c + 0x14;
            }
            DVar5 = DVar5 - 1;
          } while (DVar5 != 0);
        }
        *in_FS_OFFSET = uVar7;
        FUN_00402f10(local_18,local_20,puVar8);
        return;
      }
      FUN_00404cfc();
      *in_FS_OFFSET = uStack_68;
    }
  }
  else {
    local_c = *(undefined4 *)(param_1 + 0x10);
    puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
  }
  puVar8 = puStack_54;
  *in_FS_OFFSET = local_5c;
  puStack_54 = &LAB_00440de0;
  puStack_58 = (undefined1 *)0x440dd8;
  FUN_00405300(&local_34,3,puVar8);
  return;
}

