// rea decompile_all
// name: FUN_005bdef0
// address: 0x5bdef0
// body: available
// range: 0x5bdef0-0x5be253 inclusive
// range: 0x5be25b-0x5be28a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5bdf1b (push 0x5be28b followed by fs-segment stack chaining); handler 0x5be28b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5bdf89 (push 0x5be254 followed by fs-segment stack chaining); handler 0x5be254 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005bdef0(int param_1,int *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  char cVar3;
  undefined1 *puVar4;
  int iVar5;
  undefined4 unaff_EBX;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  int iStack_38;
  undefined1 *puStack_34;
  undefined1 *local_30;
  int *local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar5 = 5;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  LOCK();
  UNLOCK();
  local_c = 0;
  local_20 = &LAB_005be28b;
  local_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_28 = (undefined1 *)0x5bdf26;
  local_8 = param_2;
  FUN_004052dc(0);
  if (param_1 != 0) {
    local_28 = (undefined1 *)0x0;
    local_2c = (int *)0x0;
    local_30 = (undefined1 *)0x5bdf39;
    FUN_0042bae8(param_1);
    local_28 = (undefined1 *)0x5bdf41;
    FUN_005971b8(&local_20);
    local_28 = local_20;
    local_2c = &local_10;
    local_30 = (undefined1 *)0x5bdf56;
    FUN_00599cd4(param_1,0xffffffff,local_20);
    local_30 = (undefined1 *)0x5bdf5e;
    FUN_00407300(&local_20);
    cVar2 = '\0';
    local_1c = (undefined1 *)0x0;
    local_30 = (undefined1 *)0x5bdf6e;
    puVar4 = (undefined1 *)FUN_0040559c(local_10);
    if (local_8 != (int *)0x0) {
      local_30 = (undefined1 *)0x5bdf7e;
      FUN_0042a12c(local_8);
    }
    puStack_34 = &LAB_005be254;
    iStack_38 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&iStack_38;
    local_30 = (undefined1 *)((int)register0x00000010 + -4);
    puVar1 = local_1c;
LAB_005bdf8c:
    local_1c = puVar1;
    puVar1 = local_1c + 1;
    if ((int)puVar1 <= (int)puVar4) {
      if (puVar1[local_10 + -1] != '<') goto LAB_005bdf8c;
      puVar1 = local_1c + 2;
      if ((int)puVar4 < (int)puVar1) goto LAB_005be238;
      if (puVar1[local_10 + -1] == '?') {
        puVar1 = local_1c + 3;
        if ((int)puVar4 < (int)puVar1) goto LAB_005be238;
      }
      else if (puVar1[local_10 + -1] == '!') {
        local_1c = local_1c + 3;
        uVar6 = puVar4 == local_1c;
        puVar1 = local_1c;
        if ((int)puVar4 < (int)local_1c) goto LAB_005be238;
        FUN_004057fc(local_10,local_1c,2,&local_24);
        FUN_004056e8(local_24,&DAT_005be2a0);
        puVar1 = local_1c;
        if ((bool)uVar6) {
          local_1c = local_1c + 2;
          FUN_005bdda8(local_10,&local_1c,puVar4);
          puVar1 = local_1c;
          goto LAB_005bdf8c;
        }
      }
      local_1c = puVar1;
      FUN_005bd8cc(local_10,&local_1c,puVar4);
      FUN_005bd904(local_10,&local_1c,puVar4,(int)register0x00000010 + -0x14);
      if (cVar2 == '\0') {
        FUN_005bd860(local_10,&local_1c,puVar4);
        cVar3 = FUN_0059a348(unaff_EBX,&DAT_005be2ac);
        puVar1 = local_1c;
        if (cVar3 != '\0') {
          cVar2 = '\x01';
        }
        goto LAB_005bdf8c;
      }
      if (cVar2 == '\x01') {
        FUN_005bd860(local_10,&local_1c,puVar4);
        iVar5 = FUN_0059766c(unaff_EBX,&PTR_s_TITLE_00781850,2,0);
        if (iVar5 == 0) {
          cVar2 = '\x02';
          puVar1 = local_1c;
        }
        else if (iVar5 == 1) {
          cVar2 = '\x03';
          puVar1 = local_1c;
        }
        else {
          puVar1 = local_1c;
          if (iVar5 == 2) {
            cVar2 = '\x04';
          }
        }
        goto LAB_005bdf8c;
      }
      if (cVar2 != '\x03') {
        puVar1 = local_1c;
        if (cVar2 == '\x04') goto LAB_005be231;
        goto LAB_005bdf8c;
      }
      iVar5 = FUN_0059766c(unaff_EBX,&PTR_DAT_0078185c,3,0);
      if (iVar5 != 0) {
        if (iVar5 == 1) {
          FUN_005bd860(local_10,&local_1c,puVar4);
          FUN_005bddec(local_10,s_TITLE_005be2bc,&local_1c,0,puVar4);
          puVar1 = local_1c;
        }
        else if (iVar5 == 2) {
          FUN_005bd860(local_10,&local_1c,puVar4);
          FUN_005bddec(local_10,s_SCRIPT_005be2cc,&local_1c,1,puVar4);
          puVar1 = local_1c;
        }
        else {
          puVar1 = local_1c;
          if (iVar5 == 3) {
            FUN_005bd860(local_10,&local_1c,puVar4);
            puVar1 = local_1c;
          }
        }
        goto LAB_005bdf8c;
      }
      FUN_005bd8cc(local_10,&local_1c,puVar4);
      FUN_005bd904(local_10,&local_1c,puVar4,(int)register0x00000010 + -0x14);
      iVar5 = FUN_0059766c(unaff_EBX,&PTR_s_HTTP_EQUIV_0078186c,1,0);
      if (iVar5 != 0) {
        if (iVar5 == 1) {
          FUN_005bd8cc(local_10,&local_1c,puVar4);
          puVar1 = local_1c;
          if (local_1c[local_10 + -1] == '=') {
            local_1c = local_1c + 1;
            puVar1 = local_1c;
            if ((int)puVar4 < (int)local_1c) goto LAB_005be238;
            FUN_005bdce0(local_10,&local_1c,puVar4,&local_30);
            FUN_00405330(local_c,local_30);
            puVar1 = local_1c;
          }
        }
        else {
          FUN_005bd860(local_10,&local_1c,puVar4);
          puVar1 = local_1c;
        }
        goto LAB_005bdf8c;
      }
      FUN_005bd8cc(local_10,&local_1c,puVar4);
      puVar1 = local_1c;
      if (local_1c[local_10 + -1] != '=') goto LAB_005bdf8c;
      local_1c = local_1c + 1;
      puVar1 = local_1c;
      if ((int)local_1c <= (int)puVar4) {
        if (local_8 == (int *)0x0) {
          FUN_005bda64(local_10,&local_1c,puVar4,&local_2c);
          puVar1 = local_1c;
        }
        else {
          FUN_005bda64(local_10,&local_1c,puVar4,&local_28);
          (**(code **)(*local_8 + 0x38))(local_8,local_28);
          puVar1 = local_1c;
        }
        goto LAB_005bdf8c;
      }
    }
LAB_005be238:
    local_1c = puVar1;
    puVar4 = local_30;
    *in_FS_OFFSET = iStack_38;
    local_30 = (undefined1 *)0x5be25b;
    if (local_8 != (int *)0x0) {
      puStack_34 = (undefined1 *)0x5be253;
      FUN_0042a1e8(local_8,iStack_38,puVar4);
    }
    return;
  }
LAB_005be25b:
  puVar4 = local_24;
  *in_FS_OFFSET = (int)local_2c;
  local_24 = &LAB_005be292;
  local_28 = (undefined1 *)0x5be275;
  FUN_00405300(&local_30,4,puVar4);
  local_28 = (undefined1 *)0x5be27d;
  FUN_00407300(&local_20);
  local_28 = (undefined1 *)0x5be28a;
  FUN_00405300((int)register0x00000010 + -0x14,2);
  return;
LAB_005be231:
  FUN_00404cfc();
  goto LAB_005be25b;
}

