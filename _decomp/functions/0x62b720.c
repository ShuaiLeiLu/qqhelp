// rea decompile_all
// name: FUN_0062b720
// address: 0x62b720
// body: available
// range: 0x62b720-0x62b97a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x62b74b (push 0x62b97b followed by fs-segment stack chaining); handler 0x62b97b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062b720(undefined4 param_1,undefined4 *param_2)

{
  char cVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  short sVar4;
  undefined4 uVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  undefined4 unaff_ESI;
  int iVar9;
  undefined4 unaff_EDI;
  int *in_FS_OFFSET;
  undefined1 uVar10;
  undefined4 local_38;
  undefined4 local_34;
  int local_30;
  undefined4 *local_2c;
  undefined4 *local_28;
  undefined1 *local_24;
  undefined4 local_20;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = 6;
  do {
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = (undefined1 *)0x62b740;
  local_8 = param_1;
  FUN_0040578c(param_1);
  local_24 = &LAB_0062b97b;
  local_28 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  cVar1 = *PTR_DAT_0078765c;
  local_2c = (undefined4 *)0x62b763;
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004054c4((int)register0x00000010 + -0x18,cVar1);
  local_2c = (undefined4 *)0x62b76e;
  uVar5 = FUN_004058e0(unaff_ESI,local_8);
  if ((short)uVar5 < 1) {
    local_2c = (undefined4 *)0x62b825;
    iVar9 = FUN_0040559c(local_8);
    iVar9 = iVar9 + -1;
    uVar10 = iVar9 == 0;
    local_2c = (undefined4 *)0x62b834;
    FUN_00405330(param_2,&DAT_0062b9b0);
  }
  else {
    local_2c = (undefined4 *)0x62b785;
    FUN_00405330(param_2,&DAT_0062b994);
    iVar9 = CONCAT22((short)((uint)uVar5 >> 0x10),(short)uVar5 + -2);
    local_2c = (undefined4 *)0x62b791;
    pcVar6 = (char *)FUN_0040579c(local_8);
    if (*pcVar6 == cVar1) {
      local_2c = &local_8;
      local_30 = 0x62b7a4;
      iVar7 = FUN_0040559c(local_8);
      local_30 = 0x62b7b4;
      FUN_004057fc(local_8,2,iVar7 + -1);
      while( true ) {
        local_2c = (undefined4 *)0x62b7e7;
        pcVar6 = (char *)FUN_0040579c(local_8);
        uVar10 = *pcVar6 == '0';
        if (!(bool)uVar10) break;
        local_2c = (undefined4 *)0x62b7c2;
        FUN_004055a4(param_2,&DAT_0062b9a0);
        local_2c = &local_8;
        local_30 = 0x62b7ce;
        iVar7 = FUN_0040559c(local_8);
        local_30 = 0x62b7de;
        FUN_004057fc(local_8,2,iVar7 + -1);
        iVar9 = iVar9 + -1;
      }
    }
    else {
      local_2c = (undefined4 *)CONCAT31((int3)((uint)pcVar6 >> 8),DAT_0062b9a4);
      local_30 = (int)register0x00000010 + -0x1c;
      local_34 = 0x62b803;
      FUN_004054c4(&local_20,cVar1);
      uVar10 = 1;
      local_34 = 0x62b810;
      FUN_00413aa4(local_8,local_20);
      local_34 = 0x62b81b;
      FUN_00405374(&local_8,unaff_EDI);
    }
  }
  local_2c = (undefined4 *)0x62b841;
  FUN_004056e8(local_8,&DAT_0062b9b0);
  if (!(bool)uVar10) {
    local_2c = (undefined4 *)0x62b84b;
    iVar7 = FUN_0040559c(local_8);
    uVar10 = iVar7 + -1 == 0;
    local_2c = (undefined4 *)0x62b858;
    FUN_0040598c(0x30,iVar7 + -1,&local_28);
    local_2c = (undefined4 *)0x62b868;
    FUN_004055e8(&local_24,&DAT_0062b9b0,local_28);
    local_2c = (undefined4 *)0x62b873;
    FUN_004056e8(local_8,local_24);
    if (!(bool)uVar10) {
      local_2c = (undefined4 *)0x62b89e;
      FUN_00405374(&local_10,&DAT_0062b9b0);
      local_2c = (undefined4 *)0x62b8a9;
      FUN_00405374(&local_c,local_10);
      local_2c = (undefined4 *)0x62b8b1;
      sVar4 = FUN_0040559c(local_10);
      local_2c = (undefined4 *)0x62b8c1;
      FUN_0040598c(0x30,(int)(short)(sVar4 + -1),&local_30);
      local_2c = (undefined4 *)0x62b8cc;
      FUN_004055a4(&local_10,local_30);
      local_2c = (undefined4 *)0x62b8d7;
      iVar7 = FUN_0062a7f4(local_10,local_8);
      uVar10 = iVar7 == 0;
      if (iVar7 < 0) {
        local_2c = (undefined4 *)0x62b8e8;
        FUN_004055a4(&local_10,&DAT_0062b9a0);
      }
      local_2c = (undefined4 *)0x62b8ef;
      FUN_004052dc(param_2);
      while( true ) {
        local_2c = (undefined4 *)0x62b92a;
        FUN_004056e8(local_c,&DAT_0062b9a0);
        if ((bool)uVar10) break;
        local_28 = (undefined4 *)0x62b933;
        iVar7 = FUN_0040559c(*param_2);
        iVar8 = (short)(sVar4 + -1) + 0x40;
        uVar10 = iVar7 == iVar8;
        if (iVar8 <= iVar7) break;
        local_28 = &local_34;
        local_30 = 0x62b903;
        FUN_0062b4bc(local_10,local_8,&local_c);
        local_30 = 0x62b90d;
        FUN_004055a4(param_2,local_34);
        local_30 = 0x62b91d;
        FUN_004055e8(&local_10,local_c,&DAT_0062b9a0);
      }
      local_2c = (undefined4 *)0x62b949;
      FUN_0062b57c(*param_2,iVar9,&local_38);
      local_2c = (undefined4 *)0x62b953;
      FUN_00405330(param_2,local_38);
      goto LAB_0062b953;
    }
  }
  local_2c = (undefined4 *)0x62b882;
  FUN_0062b57c(*param_2,iVar9 + -1,&local_2c);
  puVar2 = local_2c;
  local_2c = (undefined4 *)0x62b88c;
  FUN_00405330(param_2,puVar2);
LAB_0062b953:
  puVar3 = local_20;
  *in_FS_OFFSET = (int)local_28;
  local_20 = &LAB_0062b982;
  local_24 = (undefined1 *)0x62b96d;
  FUN_00405300(&local_38,9,puVar3);
  local_24 = (undefined1 *)0x62b97a;
  FUN_00405300(&local_10,3);
  return;
}

