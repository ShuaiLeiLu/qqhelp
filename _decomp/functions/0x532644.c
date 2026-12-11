// rea decompile_all
// name: FUN_00532644
// address: 0x532644
// body: available
// range: 0x532644-0x532a50 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x532671 (push 0x532a51 followed by fs-segment stack chaining); handler 0x532a51 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00532644(int param_1,char param_2,int param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int extraout_ECX;
  undefined1 extraout_DL;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  undefined4 uVar8;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined1 local_5;
  
  local_14 = 0;
  local_5 = 0;
  if (param_2 != '\0') {
    puStack_34 = (undefined1 *)0x53265e;
    param_1 = FUN_00404724();
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  puStack_38 = &LAB_00532a51;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = param_3;
  cVar2 = FUN_00404544(param_3,PTR_PTR_0046fef8);
  if (cVar2 == '\0') {
    FUN_004124e0(PTR_DAT_0040bac4,1,s_TsSkinProvider_component_may_be_u_00532a80);
    FUN_00404c50();
  }
  if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
    iVar3 = FUN_0040332c();
    uVar7 = iVar3 == 0;
    if (0 < iVar3) {
      FUN_00403394(1,&local_14);
      FUN_004056e8(local_14,s__acpreview_00532ac0);
      if ((bool)uVar7) {
        uVar7 = 1;
        goto LAB_005326cd;
      }
    }
  }
  uVar7 = 0;
LAB_005326cd:
  *PTR_PTR_007865b4 = uVar7;
  *(int *)(param_1 + 0x264) = local_c;
  *(undefined1 *)(param_1 + 0x235) = 0;
  if ((*(byte *)(local_c + 0x1c) & 0x10) != 0) {
    iVar3 = FUN_004328ec(*(undefined4 *)(param_1 + 0x264));
    if (-1 < iVar3 + -1) {
      iVar6 = 0;
      do {
        uVar4 = FUN_004328c0(*(undefined4 *)(param_1 + 0x264),iVar6);
        cVar2 = FUN_00404544(uVar4,PTR_PTR_0052e690);
        if (cVar2 == '\0') {
LAB_00532758:
          uVar8 = 0;
          uVar4 = FUN_00408bc8(0,4);
          local_10 = FUN_0045b388(*(undefined4 *)(param_1 + 0x264),0xa100,uVar4,uVar8);
          if (local_10 != 0) {
            if (*(char *)(local_10 + 0x234) == '\0') {
              *(undefined1 *)(param_1 + 0x235) = 1;
            }
            else {
              FUN_00414340(&local_10);
            }
          }
        }
        else {
          iVar5 = FUN_004328c0(*(undefined4 *)(param_1 + 0x264),iVar6);
          if (param_1 == iVar5) goto LAB_00532758;
          *(undefined4 *)(param_1 + 0x264) = 0;
          FUN_004124e0(PTR_DAT_0040bac4,1,s_Only_one_instance_of_the_TsSkinP_00532ad4);
          FUN_00404c50();
        }
        iVar6 = iVar6 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  if ((*(byte *)(local_c + 0x1c) & 0x10) != 0) {
    iVar3 = FUN_004328ec(*(undefined4 *)(param_1 + 0x264));
    if (-1 < iVar3 + -1) {
      iVar6 = 0;
      do {
        uVar4 = FUN_004328c0(*(undefined4 *)(param_1 + 0x264),iVar6);
        cVar2 = FUN_00404544(uVar4,PTR_PTR_0052bb80);
        if (cVar2 != '\0') {
          uVar4 = FUN_004328c0(*(undefined4 *)(param_1 + 0x264),iVar6);
          *(undefined4 *)(param_1 + 0xc4) = uVar4;
        }
        iVar6 = iVar6 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  FUN_004322c8(param_1,0,local_c);
  *(undefined4 *)(param_1 + 0xd8) = 0;
  *(undefined4 *)(param_1 + 0xdc) = 0;
  *(undefined1 *)(param_1 + 0x234) = 0;
  *(undefined1 *)(param_1 + 0x68) = 1;
  *(undefined1 *)(param_1 + 0x96) = 1;
  *(undefined4 *)(param_1 + 0x224) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x22c) = 0xffffffff;
  *(undefined1 *)(param_1 + 0x238) = 0;
  *(undefined1 *)(param_1 + 0x85) = 1;
  *(undefined1 *)(param_1 + 0x69) = 1;
  *(undefined1 *)(param_1 + 0x84) = 1;
  *(undefined4 *)(param_1 + 0xe0) = 0;
  *(undefined4 *)(param_1 + 0x250) = 0;
  *(undefined4 *)(param_1 + 0x254) = 0;
  *(undefined4 *)(param_1 + 0x230) = 0;
  *(undefined1 *)(param_1 + 0x23b) = 0;
  *(undefined1 *)(param_1 + 0x237) = 0;
  *(undefined1 *)(param_1 + 0x239) = 0;
  uVar4 = FUN_0057078c(PTR_PTR_0056b50c,1,param_1,0);
  *(undefined4 *)(param_1 + 0xc0) = uVar4;
  FUN_0056e244(uVar4,&DAT_00532b1c);
  *(undefined4 *)(*(int *)(param_1 + 0xc0) + 0x50) = 0xe0;
  if ((DAT_00532b24 != *(short *)(*(int *)(param_1 + 0x264) + 0x54)) &&
     (*(char *)(*(int *)(param_1 + 0x264) + 0x229) != '\0')) {
    *(undefined1 *)(*(int *)(param_1 + 0xc0) + 0x28) = 1;
  }
  iVar3 = FUN_0054d050(PTR_PTR_0052e048,1);
  *(int *)(param_1 + 0x80) = iVar3;
  *(int *)(iVar3 + 0x10) = param_1;
  *(undefined1 *)(param_1 + 0x49) = 0;
  *(undefined1 *)(param_1 + 0x50) = 1;
  *(undefined4 *)(param_1 + 600) = 0;
  uVar7 = FUN_00530a60();
  *(undefined1 *)(param_1 + 0x236) = uVar7;
  *(undefined1 *)(param_1 + 0x24a) = 1;
  *(undefined1 *)(param_1 + 0x3c) = 0;
  *(undefined1 *)(param_1 + 0xd1) = 0;
  *(undefined1 *)(param_1 + 0x30) = 1;
  *(undefined1 *)(param_1 + 0x248) = 0;
  *(undefined1 *)(param_1 + 0x4b) = 0;
  *(undefined4 *)(param_1 + 0x4c) = 10;
  *(undefined1 *)(param_1 + 0x3d) = 1;
  *(undefined1 *)(param_1 + 0x3f) = 0;
  uVar4 = FUN_00547ae4(PTR_PTR_0052e3ec,1,param_1);
  *(undefined4 *)(param_1 + 0x40) = uVar4;
  uVar4 = FUN_00547b9c(PTR_PTR_0052e330,1,param_1);
  *(undefined4 *)(param_1 + 0x44) = uVar4;
  uVar4 = FUN_0054e4dc(PTR_PTR_0052e54c,1,param_1);
  *(undefined4 *)(param_1 + 0x98) = uVar4;
  *(undefined1 *)(param_1 + 0x48) = 0;
  *(undefined1 *)(param_1 + 0xd0) = 0;
  *(undefined4 *)(param_1 + 0x278) = 0;
  *(undefined4 *)(param_1 + 0x27c) = 0;
  if (((*(byte *)(param_1 + 0x1c) & 0x10) == 0) && (*(char *)(param_1 + 0x235) == '\0')) {
    *(undefined1 *)(*(int *)(param_1 + 0x264) + 0x1f8) = 0;
    uVar4 = FUN_0043b30c(PTR_LAB_00434d90,1);
    *(undefined4 *)(param_1 + 0x38) = uVar4;
    FUN_0043b8dc(uVar4);
    FUN_004369bc();
    uVar4 = FUN_00515d88(0,0);
    *(undefined4 *)(param_1 + 0x260) = uVar4;
    *(undefined1 *)(param_1 + 0xd0) = 1;
    FUN_00406a34(param_1 + 0xbc,PTR_DAT_004ae350,1,0);
    *(undefined4 *)(param_1 + 0x268) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x250) = *(undefined4 *)(*(int *)(param_1 + 0x264) + 0x38);
    *(undefined4 *)(param_1 + 0x254) = *(undefined4 *)(*(int *)(param_1 + 0x264) + 0x3c);
    iVar3 = *(int *)(param_1 + 0x264);
    *(int *)(iVar3 + 0x3c) = param_1;
    *(code **)(iVar3 + 0x38) = FUN_005349a4;
    FUN_00522a30();
    *(undefined1 *)(param_1 + 0x25c) = 1;
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_00532a58;
  puStack_38 = (undefined1 *)0x532a50;
  FUN_004052dc(&local_14,uStack_3c,puVar1);
  return;
}

