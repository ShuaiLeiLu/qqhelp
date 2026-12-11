// rea decompile_all
// name: FUN_006f8b00
// address: 0x6f8b00
// body: available
// range: 0x6f8b00-0x6f92d6 inclusive
// range: 0x6f92e1-0x6f930a inclusive
// range: 0x6f931e-0x6f932b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f8b2c (push 0x6f93b0 followed by fs-segment stack chaining); handler 0x6f93b0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f8b3a (push 0x6f933d followed by fs-segment stack chaining); handler 0x6f933d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f8b72 (push 0x6f932c followed by fs-segment stack chaining); handler 0x6f932c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f8ba2 (push 0x6f930b followed by fs-segment stack chaining); handler 0x6f930b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6f8bb0 (push 0x6f92d7 followed by fs-segment stack chaining); handler 0x6f92d7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing reports a terminal call at 0x6f92c8 to 0x407e60 KERNEL32.DLL::ExitProcess (external=false, thunk=true, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_006f8b00(int param_1,undefined4 param_2)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  int *piVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  int *extraout_EDX;
  uint uVar8;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar9;
  float10 in_ST1;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined4 local_70;
  undefined *local_6c;
  undefined *local_68;
  int *local_64;
  int *local_60;
  int *local_5c;
  int *local_58;
  int *local_54;
  undefined1 *local_50;
  int *local_4c;
  undefined1 *local_48;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  undefined4 *local_24;
  int *local_20;
  
  iVar7 = 0xd;
  do {
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  local_20 = (int *)0x6f8b21;
  FUN_00407374(param_2);
  local_24 = &DAT_006f93b0;
  local_28 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = &DAT_006f933d;
  local_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = (int *)0x6f8b48;
  local_2c = (int *)((int)register0x00000010 + -4);
  local_20 = (int *)((int)register0x00000010 + -4);
  iVar7 = (*pcRam00000090)();
  local_38 = *(int **)(iVar7 + 8);
  local_3c = (int *)0x6f8b64;
  FUN_00406a34(param_1 + 0xa4,PTR_DAT_006eb4f4,1);
  local_3c = (int *)&LAB_006f932c;
  local_40 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  local_44 = (int *)0x6f8b80;
  local_38 = (int *)((int)register0x00000010 + -4);
  iVar7 = (**(code **)(*local_20 + 0x90))();
  local_24 = *(undefined4 **)(iVar7 + 8);
  if ((int)local_24 + -1 < 0) {
    *in_FS_OFFSET = local_40;
    return;
  }
  local_48 = &LAB_006f930b;
  local_4c = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_4c;
  local_54 = (int *)&LAB_006f92d7;
  local_58 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_58;
  *(undefined4 *)(*(int *)(param_1 + 0xa4) + 8) = 0;
  local_5c = (int *)0x6f8bd1;
  local_50 = (undefined1 *)((int)register0x00000010 + -4);
  local_44 = (int *)((int)register0x00000010 + -4);
  uVar3 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f8bdc;
  FUN_005ecadc(uVar3,0,&local_28);
  local_5c = (int *)0x6f8be9;
  uVar3 = (**(code **)(*local_28 + 0x34))(local_28,u_landid_006f93c4);
  **(undefined4 **)(param_1 + 0xa4) = uVar3;
  *(undefined1 *)(*(int *)(param_1 + 0xa4) + 0x18) = 0;
  local_5c = (int *)0x6f8c16;
  uVar3 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f8c21;
  FUN_005ecadc(uVar3,0,&local_2c);
  local_5c = (int *)0x6f8c2e;
  uVar3 = (**(code **)(*local_2c + 0x34))(local_2c,&DAT_006f93d8);
  *(undefined4 *)(*(int *)(param_1 + 0xa4) + 4) = uVar3;
  local_5c = (int *)0x6f8c4f;
  uVar3 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,uVar3);
  *(undefined4 *)(*(int *)(param_1 + 0xa4) + 0xc) = uVar3;
  local_5c = (int *)0x6f8c6b;
  uVar3 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f8c76;
  FUN_005ecadc(uVar3,0,&local_30);
  local_5c = (int *)0x6f8c83;
  uVar3 = (**(code **)(*local_30 + 0x34))(local_30,&DAT_006f93e0);
  *(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x2c) = uVar3;
  local_60 = (int *)0x6f8ca0;
  local_5c = (int *)((int)register0x00000010 + -4);
  FUN_006f87bc();
  piVar4 = local_5c;
  local_5c = (int *)0x6f8cac;
  uVar3 = (**(code **)(*local_20 + 0x90))(local_20,*local_20,piVar4);
  local_5c = (int *)0x6f8cb7;
  FUN_005ecadc(uVar3,0,&local_34);
  local_5c = (int *)0x6f8cc4;
  uVar3 = (**(code **)(*local_34 + 0x34))(local_34,u_bitmap_006f93e8);
  *(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x14) = uVar3;
  local_5c = (int *)0x6f8ce0;
  uVar3 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f8ceb;
  FUN_005ecadc(uVar3,0,&local_38);
  local_5c = (int *)0x6f8cf8;
  (**(code **)(*local_38 + 0x34))(local_38,&DAT_006f93fc);
  local_5c = (int *)0x6f8d06;
  uVar3 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f8d11;
  FUN_005ecadc(uVar3,0,&local_3c);
  local_5c = (int *)0x6f8d1e;
  (**(code **)(*local_3c + 0x34))(local_3c,&DAT_006f9404);
  local_5c = (int *)0x6f8d2c;
  uVar3 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f8d37;
  FUN_005ecadc(uVar3,0,&local_40);
  local_5c = (int *)0x6f8d44;
  (**(code **)(*local_40 + 0x2c))(local_40,&DAT_006f940c);
  local_60 = (int *)0x6f8d4f;
  local_5c = (int *)((int)register0x00000010 + -4);
  FUN_006f8894();
  piVar4 = local_5c;
  local_5c = (int *)0x6f8d5b;
  uVar3 = (**(code **)(*local_20 + 0x90))(local_20,*local_20,piVar4);
  local_5c = (int *)0x6f8d66;
  FUN_005ecadc(uVar3,0,&local_44);
  local_5c = (int *)0x6f8d73;
  iVar7 = (**(code **)(*local_44 + 0x34))(local_44,&DAT_006f9414);
  *(int *)(*(int *)(param_1 + 0xa4) + 0x10) = iVar7 + 1;
  local_5c = (int *)0x6f8d90;
  uVar3 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f8d9b;
  FUN_005ecadc(uVar3,0,&local_4c);
  local_5c = (int *)0x6f8dab;
  (**(code **)(*local_4c + 0x4c))(local_4c,&DAT_006f941c,&local_48);
  local_5c = (int *)0x6f8dc4;
  FUN_00405564(*(int *)(param_1 + 0xa4) + 0x3c,local_48);
  local_5c = *(int **)(DAT_0078dc08 + 0x24);
  local_60 = *(int **)(DAT_0078dc08 + 0x20);
  local_64 = (int *)0x6f8dd7;
  FUN_0040d194(&local_50);
  local_5c = (int *)0x6f8df0;
  iVar7 = FUN_004058e0(local_50,*(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x3c));
  if (iVar7 < 1) {
    *(undefined1 *)(*(int *)(param_1 + 0xa4) + 0x40) = 0;
  }
  else {
    *(undefined1 *)(*(int *)(param_1 + 0xa4) + 0x40) = 1;
  }
  local_5c = (int *)0x6f8e25;
  uVar3 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f8e30;
  FUN_005ecadc(uVar3,0,&local_54);
  local_5c = (int *)0x6f8e3d;
  uVar3 = (**(code **)(*local_54 + 0x34))(local_54,&DAT_006f9424);
  *(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x30) = uVar3;
  local_5c = (int *)0x6f8e59;
  uVar3 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f8e64;
  FUN_005ecadc(uVar3,0,&local_58);
  local_5c = (int *)0x6f8e71;
  uVar3 = (**(code **)(*local_58 + 0x34))(local_58,&DAT_006f942c);
  *(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x34) = uVar3;
  local_5c = (int *)0x6f8e8d;
  uVar3 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f8e98;
  FUN_005ecadc(uVar3,0,&local_5c);
  piVar4 = local_5c;
  iVar7 = *local_5c;
  local_5c = (int *)0x6f8ea5;
  uVar3 = (**(code **)(iVar7 + 0x34))(piVar4,&DAT_006f9434);
  *(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x38) = uVar3;
  if (*(char *)(*(int *)(param_1 + 0xa4) + 0x19) == '\x02') {
    iVar7 = *(int *)(*(int *)(param_1 + 0xa4) + 0x34);
    if ((iVar7 < 1) || (*(int *)(*(int *)(param_1 + 0xa4) + 0x38) < iVar7)) {
      *(undefined1 *)(*(int *)(param_1 + 0xa4) + 0x41) = 0;
    }
    else {
      *(undefined1 *)(*(int *)(param_1 + 0xa4) + 0x41) = 1;
    }
  }
  local_5c = (int *)0x6f8f17;
  uVar3 = (**(code **)(*local_20 + 0x90))();
  local_5c = (int *)0x6f8f22;
  FUN_005ecadc(uVar3,0,&local_60);
  local_5c = (int *)0x6f8f2f;
  uVar3 = (**(code **)(*local_60 + 0x34))(local_60,&DAT_006f943c);
  *(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x58) = uVar3;
  if (*(int *)(*(int *)(param_1 + 0xa4) + 0xc) == 0) {
    if (0 < *(int *)(*(int *)(param_1 + 0xa4) + 4)) {
      local_5c = (int *)0x6f9248;
      FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 0xa4) + 4),&local_6c);
      local_5c = (int *)0x6f9258;
      FUN_004055e8(&local_68,&DAT_006f9450,local_6c);
      local_5c = (int *)0x6f9267;
      FUN_006d28f8(PTR_DAT_006cc754,local_68,0);
      local_5c = (int *)0x40040;
      local_60 = (int *)&DAT_006f9468;
      local_64 = *(int **)PTR_DAT_0078762c;
      local_68 = &DAT_006f9474;
      local_6c = &DAT_006f9480;
      local_70 = *(undefined4 *)PTR_DAT_00787200;
      puVar12 = &DAT_006f9474;
      puVar11 = &DAT_006f9490;
      uVar3 = *(undefined4 *)(param_1 + 0x18);
      puVar10 = &DAT_006f94a0;
      FUN_0040565c(&local_70,9);
      uVar6 = FUN_0040579c(local_70);
      FUN_0047aa84(*(undefined4 *)PTR_DAT_007870d0,uVar6,&DAT_006f94d0,puVar10,uVar3,puVar11,puVar12
                  );
                    /* WARNING: Subroutine does not return */
      ExitProcess(0);
    }
  }
  else {
    local_60 = (int *)0x6f8f5e;
    local_5c = (int *)((int)register0x00000010 + -4);
    uVar3 = FUN_006f8918();
    *(undefined4 *)(*(int *)(param_1 + 0xa4) + 0x2c) = uVar3;
    fVar9 = in_ST0;
    if (*(int *)(*(int *)(param_1 + 0xa4) + 0x2c) < 6) {
      local_5c = (int *)0x6f8f8f;
      uVar3 = (**(code **)(*local_20 + 0x90))();
      local_5c = (int *)0x6f8f9a;
      FUN_005ecadc(uVar3,0,&local_64);
      local_5c = (int *)0x6f8fa7;
      local_60 = (int *)(**(code **)(*local_64 + 0x34))(local_64,&DAT_006f9444);
      local_68 = (undefined *)0x6f8faf;
      local_64 = (int *)((int)register0x00000010 + -4);
      local_5c = extraout_EDX;
      piVar4 = (int *)FUN_006f8918();
      if ((int *)((int)piVar4 >> 0x1f) == local_5c) {
        bVar1 = piVar4 <= local_60;
      }
      else {
        bVar1 = (int)piVar4 >> 0x1f <= (int)local_5c;
      }
      *(bool *)(*(int *)(param_1 + 0xa4) + 0x42) = bVar1;
      fVar9 = in_ST0;
    }
    in_ST0 = in_ST1;
    local_5c = (int *)0x6f8ff1;
    cVar2 = FUN_0074179c(DAT_0078dc08,*(undefined4 *)(*(int *)(param_1 + 0xa4) + 4));
    if (cVar2 != '\0') {
      *(undefined1 *)(*(int *)(param_1 + 0xa4) + 0x42) = 1;
    }
    uVar5 = *(uint *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc) + 0x6c);
    if ((*(int *)(*(int *)(param_1 + 0xa4) + 0x14) == 2) &&
       (*(char *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc) + 0x25) == '\0')) {
      uVar8 = ((int)(uVar5 * 9) / 6000) * 600;
      uVar5 = *(uint *)(*(int *)(param_1 + 0xa4) + 0x58);
      local_60 = (int *)(uVar8 + uVar5);
      local_5c = (int *)(((int)uVar8 >> 0x1f) + (uint)CARRY4(uVar8,uVar5));
      local_64 = (int *)0x6f908b;
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(*(int *)(param_1 + 0xa4) + 0x50) = (double)fVar9;
    }
    else if (*(int *)(*(int *)(param_1 + 0xa4) + 0x14) == 4) {
      if (*(char *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc) + 0x25) == '\0') {
        uVar5 = ((int)(uVar5 << 3) / 6000) * 600;
      }
      else {
        uVar5 = (int)(uVar5 * 9) / 10;
      }
      uVar8 = *(uint *)(*(int *)(param_1 + 0xa4) + 0x58);
      local_60 = (int *)(uVar5 + uVar8);
      local_5c = (int *)(((int)uVar5 >> 0x1f) + (uint)CARRY4(uVar5,uVar8));
      local_64 = (int *)0x6f9127;
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(*(int *)(param_1 + 0xa4) + 0x50) = (double)fVar9;
    }
    else if (*(int *)(*(int *)(param_1 + 0xa4) + 0x14) == 8) {
      if (*(char *)(*(int *)(*(int *)(param_1 + 0xa4) + 0xc) + 0x25) == '\0') {
        iVar7 = uVar5 * 3;
        if (iVar7 < 0) {
          iVar7 = iVar7 + 3;
        }
        uVar5 = (int)(CONCAT44(iVar7 >> 0x1f,iVar7 >> 2) / 600) * 600;
      }
      else {
        uVar5 = (int)(uVar5 << 3) / 10;
      }
      uVar8 = *(uint *)(*(int *)(param_1 + 0xa4) + 0x58);
      local_60 = (int *)(uVar5 + uVar8);
      local_5c = (int *)(((int)uVar5 >> 0x1f) + (uint)CARRY4(uVar5,uVar8));
      local_64 = (int *)0x6f91c3;
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(*(int *)(param_1 + 0xa4) + 0x50) = (double)fVar9;
    }
    else {
      uVar8 = *(uint *)(*(int *)(param_1 + 0xa4) + 0x58);
      local_60 = (int *)(uVar5 + uVar8);
      local_5c = (int *)(((int)uVar5 >> 0x1f) + (uint)CARRY4(uVar5,uVar8));
      local_64 = (int *)0x6f9204;
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(*(int *)(param_1 + 0xa4) + 0x50) = (double)fVar9;
    }
  }
  piVar4 = local_44;
  *in_FS_OFFSET = local_58;
  *in_FS_OFFSET = local_4c;
  local_44 = (int *)&DAT_006f9312;
  local_48 = (undefined1 *)0x6f92f8;
  FUN_006cee98(PTR_DAT_006cc754,local_4c,piVar4);
  *(double *)(*(int *)(param_1 + 0xa4) + 0x60) = (double)in_ST0;
  return;
}

