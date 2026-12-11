// rea decompile_all
// name: FUN_00728298
// address: 0x728298
// body: available
// range: 0x728298-0x728434 inclusive
// range: 0x72844d-0x728533 inclusive
// range: 0x72853e-0x728593 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7282c3 (push 0x728594 followed by fs-segment stack chaining); handler 0x728594 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x7282d1 (push 0x728534 followed by fs-segment stack chaining); handler 0x728534 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00728298(int param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int extraout_EDX;
  int extraout_EDX_00;
  int *unaff_ESI;
  int *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  int local_38;
  undefined4 local_34;
  int *local_30;
  undefined1 *local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  uint local_10;
  int local_c;
  undefined4 local_8;
  
  iVar6 = 6;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_20 = (int *)0x7282b8;
  local_8 = param_2;
  FUN_00407374(param_2);
  local_24 = &LAB_00728594;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_30 = (int *)&LAB_00728534;
  local_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  local_38 = 0x7282e5;
  local_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_20 = (int *)((int)register0x00000010 + -4);
  FUN_00406b60(param_1 + 0x334,PTR_DAT_006ebae8);
  local_38 = 0x7282f2;
  iVar6 = (**(code **)(*local_8 + 0x5c))(local_8,u_land_007285a8);
  iVar6 = *(int *)(iVar6 + 8);
  if (-1 < iVar6 + -1) {
    local_c = 0;
    do {
      local_38 = 0x728314;
      iVar2 = FUN_00406858(*(undefined4 *)(param_1 + 0x334));
      local_38 = iVar2 + 1;
      FUN_00406a34(param_1 + 0x334,PTR_DAT_006ebae8,1);
      local_38 = 0x728340;
      uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_land_007285a8);
      local_38 = 0x72834b;
      FUN_005ecadc(uVar3,local_c,(int)register0x00000010 + -0x18);
      local_38 = 0x728358;
      uVar3 = (**(code **)(*unaff_ESI + 0x34))(unaff_ESI,u_landid_007285b8);
      *(undefined4 *)(*(int *)(param_1 + 0x334) + iVar2 * 0x18) = uVar3;
      local_38 = 0x728371;
      uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_land_007285a8);
      local_38 = 0x72837c;
      FUN_005ecadc(uVar3,local_c,(int)register0x00000010 + -0x1c);
      local_38 = 0x728389;
      uVar3 = (**(code **)(*unaff_EDI + 0x34))(unaff_EDI,u_crop_id_007285cc);
      *(undefined4 *)(*(int *)(param_1 + 0x334) + 4 + iVar2 * 0x18) = uVar3;
      local_38 = 0x7283a3;
      uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_land_007285a8);
      local_38 = 0x7283ae;
      FUN_005ecadc(uVar3,local_c,&local_20);
      local_38 = 0x7283bb;
      uVar3 = (**(code **)(*local_20 + 0x34))(local_20,u_level_007285e0);
      *(undefined4 *)(*(int *)(param_1 + 0x334) + 0xc + iVar2 * 0x18) = uVar3;
      local_38 = 0x7283dd;
      FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 0x334) + 4 + iVar2 * 0x18),&local_2c);
      local_38 = 0x7283ea;
      FUN_004055a4(&local_2c,s__name_007285f4);
      local_38 = 0x7283f5;
      FUN_00405b74(&local_28,local_2c);
      local_38 = 0x728407;
      (**(code **)(**(int **)PTR_DAT_00786550 + 0x4c))(*(int **)PTR_DAT_00786550,local_28,&local_24)
      ;
      local_38 = 0x72841c;
      FUN_00405564(*(int *)(param_1 + 0x334) + 8 + iVar2 * 0x18,local_24);
      switch(*(undefined4 *)(*(int *)(param_1 + 0x334) + 0xc + iVar2 * 0x18)) {
      case 0:
        local_10 = 10;
        break;
      case 1:
        local_10 = 0x712;
        break;
      case 2:
        local_10 = 0xe1a;
        break;
      case 3:
        local_10 = 0x1c2a;
        break;
      case 4:
        local_10 = 0x2a3a;
        break;
      case 5:
        local_10 = 0x384a;
        break;
      default:
        local_10 = 0;
      }
      local_38 = 0x728495;
      uVar3 = (**(code **)(*local_8 + 0x5c))(local_8,u_land_007285a8);
      local_38 = 0x7284a0;
      FUN_005ecadc(uVar3,local_c,&local_30);
      local_38 = 0x7284ad;
      uVar4 = (**(code **)(*local_30 + 0x34))(local_30,u_plantTime_00728600);
      local_38 = extraout_EDX - (uint)(uVar4 < local_10);
      FUN_0040d0a8(*(undefined4 *)(*(int *)(param_1 + 0x334) + 4 + iVar2 * 0x18),&local_38);
      FUN_004055a4(&local_38,s__growing_0072861c);
      FUN_00405b74(&local_34,local_38);
      uVar5 = (**(code **)(**(int **)PTR_DAT_00786550 + 0x34))(*(int **)PTR_DAT_00786550,local_34);
      local_38 = extraout_EDX_00 + local_38 + (uint)CARRY4(uVar5,uVar4 - local_10);
      FUN_006cdb5c(PTR_DAT_006cc700);
      *(double *)(*(int *)(param_1 + 0x334) + 0x10 + iVar2 * 0x18) = (double)in_ST0;
      local_c = local_c + 1;
      iVar6 = iVar6 + -1;
      in_ST0 = in_ST1;
      in_ST1 = in_ST2;
      in_ST2 = in_ST3;
      in_ST3 = in_ST4;
      in_ST4 = in_ST5;
      in_ST5 = in_ST6;
      in_ST6 = in_ST7;
    } while (iVar6 != 0);
  }
  piVar1 = local_20;
  *in_FS_OFFSET = local_34;
  *in_FS_OFFSET = local_28;
  local_20 = (int *)&LAB_0072859b;
  local_24 = (undefined1 *)0x728553;
  FUN_004052dc(&local_38,local_28,piVar1);
  local_24 = (undefined1 *)0x72855b;
  FUN_004059e8(&local_34);
  local_24 = (undefined1 *)0x728563;
  FUN_00407300(&local_30);
  local_24 = (undefined1 *)0x72856b;
  FUN_004052dc(&local_2c);
  local_24 = (undefined1 *)0x728578;
  FUN_00405a00(&local_28,2);
  local_24 = (undefined1 *)0x72858b;
  FUN_00405f54(&local_20,PTR_DAT_005e53f8,3);
  local_24 = (undefined1 *)0x728593;
  FUN_00407300(&local_8);
  return;
}

