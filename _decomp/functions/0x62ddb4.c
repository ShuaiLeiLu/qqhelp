// rea decompile_all
// name: FUN_0062ddb4
// address: 0x62ddb4
// body: available
// range: 0x62ddb4-0x62df0e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62ddd5 (push 0x62df0f followed by fs-segment stack chaining); handler 0x62df0f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062ddb4(int param_1,undefined4 *param_2)

{
  char cVar1;
  bool bVar2;
  undefined1 *puVar3;
  char *pcVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar10;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  int local_18;
  int local_14;
  char *local_10;
  char *local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_18 = 0;
  puStack_30 = &LAB_0062df0f;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  bVar2 = false;
  local_8 = param_1;
  local_c = (char *)FUN_0040579c(*param_2);
  local_14 = 0;
  iVar8 = 0;
  FUN_004052dc(&local_18);
  do {
    pcVar4 = local_c;
    if (*local_c == '\0') {
      iVar8 = *(int *)(local_8 + 8);
      if (-1 < iVar8 + -1) {
        iVar9 = 0;
        do {
          uVar6 = (uint)DAT_0062df20;
          puVar10 = &local_1c;
          iVar7 = FUN_00428d5c(local_8,iVar9);
          FUN_00413aa4(*param_2,*(undefined4 *)(iVar7 + 4),0,puVar10,uVar6);
          FUN_00405330(param_2,local_1c);
          iVar9 = iVar9 + 1;
          iVar8 = iVar8 + -1;
        } while (iVar8 != 0);
      }
      puVar3 = puStack_2c;
      *in_FS_OFFSET = uStack_34;
      puStack_2c = &LAB_0062df16;
      puStack_30 = (undefined1 *)0x62df0e;
      FUN_00405300(&local_1c,2,puVar3);
      return;
    }
    iVar9 = iVar8;
    if ((*local_c == '\"') || (*local_c == '\'')) {
      bVar2 = (bool)(bVar2 ^ 1);
    }
    else {
      cVar1 = *local_c;
      if ((cVar1 != '#') && (((cVar1 != ',' && (cVar1 != '.')) && (cVar1 != '0')))) {
        local_10 = local_c;
        do {
          if ((!bVar2) &&
             (((cVar1 = *local_c, cVar1 == '#' || (cVar1 == ',')) ||
              ((cVar1 == '.' || (cVar1 == '0')))))) goto LAB_0062de60;
          local_c = local_c + 1;
          iVar9 = iVar9 + 1;
        } while (((*local_c != '\"') && (*local_c != '\'')) && (*local_c != '\0'));
        bVar2 = false;
LAB_0062de60:
        local_14 = iVar8;
        FUN_004053cc(&local_18,pcVar4,(int)local_c - (int)pcVar4);
      }
    }
    if ((!bVar2) && (local_18 != 0)) {
      uVar5 = FUN_0062dd38(PTR_LAB_0062dccc,1,local_18,local_14);
      FUN_00428b94(local_8,uVar5);
      FUN_004052dc(&local_18);
    }
    if (*local_c != '\0') {
      local_c = local_c + 1;
    }
    iVar8 = iVar9 + 1;
  } while( true );
}

