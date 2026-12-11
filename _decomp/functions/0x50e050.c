// rea decompile_all
// name: FUN_0050e050
// address: 0x50e050
// body: available
// range: 0x50e050-0x50e37e inclusive
// range: 0x50e386-0x50e4f7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x50e27b (push 0x50e37f followed by fs-segment stack chaining); handler 0x50e37f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050e050(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  short sVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined1 local_34 [8];
  undefined1 local_2c [16];
  undefined4 local_1c;
  undefined4 uStack_18;
  int local_14;
  undefined4 uStack_10;
  int *local_c;
  undefined4 local_8;
  
  *(undefined1 *)(param_4 + -1) = 0;
  local_1c = *(undefined4 *)(param_4 + -0x11);
  uStack_18 = *(undefined4 *)(param_4 + -0xd);
  local_14 = *(int *)(param_4 + -9);
  uStack_10 = *(undefined4 *)(param_4 + -5);
  local_8 = param_1;
  if (0 < *(int *)(param_4 + -0x18)) {
    if (*(char *)(param_4 + -0x19) == '\0') {
      if (-1 < *(int *)(param_4 + -0x20)) {
        puStack_44 = (undefined1 *)0x50e10d;
        iVar3 = FUN_00406858(*(undefined4 *)(*(int *)(param_4 + 8) + 0x788c));
        if (*(int *)(param_4 + -0x20) < iVar3) {
          iVar3 = *(int *)(param_4 + -0x20);
          if ((char)*(undefined2 *)(*(int *)(*(int *)(param_4 + 8) + 0x788c) + 0x1e + iVar3 * 0x38)
              == '\0') {
            iVar3 = *(int *)(param_4 + -0x20);
            puStack_44 = (undefined1 *)(*(int *)(*(int *)(param_4 + 8) + 0x788c) + iVar3 * 0x38);
            sVar1 = *(short *)(*(int *)(*(int *)(param_4 + 8) + 0x788c) + 0x22 + iVar3 * 0x38);
            puStack_48 = (undefined1 *)
                         CONCAT31((int3)(char)((ushort)sVar1 >> 8),PTR_DAT_00786700[sVar1]);
            uStack_4c = 0x50e1c6;
            uVar4 = FUN_0043b8dc(*local_8);
            uStack_4c = 0x50e1e0;
            FUN_00516320(uVar4,&local_1c,
                         *(undefined4 *)(*(int *)(*(int *)(param_4 + 8) + 0x788c) + iVar3 * 0x38));
          }
          else {
            puStack_44 = (undefined1 *)(*(int *)(*(int *)(param_4 + 8) + 0x788c) + iVar3 * 0x38);
            sVar1 = *(short *)(*(int *)(*(int *)(param_4 + 8) + 0x788c) + 0x22 + iVar3 * 0x38);
            puStack_48 = (undefined1 *)
                         CONCAT31((int3)(char)((ushort)sVar1 >> 8),PTR_DAT_00786700[sVar1]);
            uStack_4c = 0x50e17f;
            FUN_00516968(*local_8,&local_1c,*(undefined4 *)(param_4 + 0x1c));
          }
          *(undefined1 *)(param_4 + -1) = 1;
        }
      }
    }
    else if (-1 < *(int *)(param_4 + -0x20)) {
      puStack_44 = (undefined1 *)0x50e0a4;
      iVar3 = FUN_00406858(*(undefined4 *)(*(int *)(param_4 + 8) + 0x7890));
      if (*(int *)(param_4 + -0x20) < iVar3) {
        puStack_44 = (undefined1 *)(param_4 + -0x58);
        puStack_48 = (undefined1 *)0x0;
        uStack_4c = 0x50e0c3;
        uVar4 = FUN_0043b8dc(*local_8);
        uStack_4c = 0x50e0e3;
        FUN_00516320(uVar4,&local_1c,
                     *(undefined4 *)
                      (*(int *)(*(int *)(param_4 + 8) + 0x7890) + *(int *)(param_4 + -0x20) * 0xc));
        *(undefined1 *)(param_4 + -1) = 1;
      }
    }
    if (local_14 != -1) {
      puStack_44 = (undefined1 *)0x50e1f7;
      cVar2 = FUN_0043b9c8(*local_8);
      if (cVar2 == '\a') {
        puStack_44 = (undefined1 *)0xff;
        puStack_48 = (undefined1 *)0x50e213;
        FUN_005239c8(*local_8,&local_1c,*(undefined4 *)(param_4 + -0x5c));
      }
      else {
        puStack_44 = (undefined1 *)0x50e21f;
        FUN_0043b8dc(*local_8);
        puStack_44 = (undefined1 *)0x50e224;
        uVar4 = FUN_00436ed0();
        puStack_44 = (undefined1 *)0x50e232;
        FUN_00510860(uVar4,&local_1c,*(undefined4 *)(param_4 + -0x5c));
      }
    }
  }
  if (0 < *(int *)(param_4 + -0x60)) {
    if (*(char *)(param_4 + -1) != '\0') {
      puStack_44 = (undefined1 *)0x50e259;
      puStack_44 = (undefined1 *)FUN_0055aa68(param_4 + -0x11,1);
      puStack_48 = (undefined1 *)0x50e267;
      uVar4 = FUN_0055aa54(param_4 + -0x11,1);
      puVar7 = puStack_44;
      puStack_44 = (undefined1 *)0x50e26d;
      local_c = (int *)FUN_00515d88(uVar4,puVar7);
      puStack_48 = &LAB_0050e37f;
      uStack_4c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_4c;
      puStack_44 = local_2c + 0x28;
      iVar3 = FUN_0040559c(*(undefined4 *)(param_4 + -100));
      if (iVar3 < 1) {
        cVar2 = FUN_0043b9c8(local_c);
        if (cVar2 == '\a') {
          FUN_005239c8(local_c,param_4 + -0x11,*(undefined4 *)(param_4 + -0x5c),0xff);
        }
        else {
          FUN_0043b8dc(local_c);
          uVar4 = FUN_00436ed0();
          FUN_00510860(uVar4,param_4 + -0x11,*(undefined4 *)(param_4 + -0x5c));
        }
      }
      else {
        uVar9 = 0;
        uVar8 = 0;
        uVar4 = (**(code **)(*local_c + 0x20))();
        puVar7 = local_2c;
        uVar5 = (**(code **)(*local_c + 0x2c))();
        FUN_00407b64(0,0,uVar5,puVar7,uVar4);
        FUN_004b6004(local_c,local_2c,*(undefined4 *)(param_4 + -0x68),uVar8,uVar9);
      }
      uVar4 = (**(code **)(*local_c + 0x20))();
      puVar7 = local_2c;
      uVar5 = (**(code **)(*local_c + 0x2c))();
      FUN_00407b64(0,0,uVar5,puVar7,uVar4);
      puVar7 = local_2c;
      FUN_00407b80(*(undefined4 *)(param_4 + -0x11),*(undefined4 *)(param_4 + -0xd),local_34,puVar7)
      ;
      FUN_00512efc(*local_8,local_c,(*(int *)(param_4 + -0x18) * 0xff) / 100,local_34,puVar7);
      puVar7 = puStack_44;
      *in_FS_OFFSET = uStack_4c;
      puStack_44 = (undefined1 *)0x50e3fc;
      puStack_48 = (undefined1 *)0x50e37e;
      FUN_00414340(&local_c,uStack_4c,puVar7);
      return;
    }
    puStack_44 = (undefined1 *)0x50e391;
    iVar3 = FUN_0040559c(*(undefined4 *)(param_4 + -100));
    if (iVar3 < 1) {
      puStack_44 = (undefined1 *)0x50e3bb;
      cVar2 = FUN_0043b9c8(*local_8);
      if (cVar2 == '\a') {
        puStack_44 = (undefined1 *)0xff;
        puStack_48 = (undefined1 *)0x50e3da;
        FUN_005239c8(*local_8,param_4 + -0x11,*(undefined4 *)(param_4 + -0x5c));
      }
      else {
        puStack_44 = (undefined1 *)0x50e3e6;
        FUN_0043b8dc(*local_8);
        puStack_44 = (undefined1 *)0x50e3eb;
        uVar4 = FUN_00436ed0();
        puStack_44 = (undefined1 *)0x50e3fc;
        FUN_00510860(uVar4,param_4 + -0x11,*(undefined4 *)(param_4 + -0x5c));
      }
    }
    else {
      puStack_44 = (undefined1 *)0x0;
      puStack_48 = (undefined1 *)0x0;
      uStack_4c = 0x50e3af;
      FUN_004b6004(*local_8,param_4 + -0x11,*(undefined4 *)(param_4 + -0x68));
    }
  }
  uVar6 = (*(int *)(param_4 + -0x60) + *(int *)(param_4 + -0x18)) - 1;
  if (uVar6 < 99) {
    puStack_44 = *(undefined1 **)(param_4 + -0x5c);
    puStack_48 = (undefined1 *)0x50e439;
    FUN_00523824(*local_8,param_4 + -0x11,*(char *)(param_4 + -0x60) + *(char *)(param_4 + -0x18));
  }
  else if (uVar6 != 99) {
    if ((*(char *)(*(int *)(param_4 + 0x1c) + 0x20) == '\0') && (*(int *)(param_4 + -0x6c) == 100))
    {
      puStack_44 = (undefined1 *)0x50e45d;
      cVar2 = FUN_0043b9c8(*local_8);
      if (cVar2 == '\a') {
        puStack_44 = (undefined1 *)0xff;
        puStack_48 = (undefined1 *)0x50e47f;
        FUN_005239c8(*local_8,param_4 + -0x11,*(undefined4 *)(*(int *)(param_4 + 0x1c) + 0xc));
      }
      else {
        puStack_44 = (undefined1 *)0x50e48b;
        FUN_0043b8dc(*local_8);
        puStack_44 = (undefined1 *)0x50e490;
        uVar4 = FUN_00436ed0();
        puStack_44 = (undefined1 *)0x50e4a4;
        FUN_00510860(uVar4,param_4 + -0x11,*(undefined4 *)(*(int *)(param_4 + 0x1c) + 0xc));
      }
    }
    else {
      puStack_44 = (undefined1 *)0x50e4b0;
      cVar2 = FUN_0043b9c8(*local_8);
      if (cVar2 == '\a') {
        puStack_44 = (undefined1 *)0xff;
        puStack_48 = (undefined1 *)0x50e4cf;
        FUN_005239c8(*local_8,param_4 + -0x11,*(undefined4 *)(param_4 + -0x5c));
      }
      else {
        puStack_44 = (undefined1 *)0x50e4db;
        FUN_0043b8dc(*local_8);
        puStack_44 = (undefined1 *)0x50e4e0;
        uVar4 = FUN_00436ed0();
        puStack_44 = (undefined1 *)0x50e4f1;
        FUN_00510860(uVar4,param_4 + -0x11,*(undefined4 *)(param_4 + -0x5c));
      }
    }
  }
  return;
}

