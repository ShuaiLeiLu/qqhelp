// rea decompile_all
// name: FUN_00547e34
// address: 0x547e34
// body: available
// range: 0x547e34-0x5480fa inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x547e5c (push 0x5480fb followed by fs-segment stack chaining); handler 0x5480fb lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00547e34(int param_1,int param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined1 local_2c [4];
  int local_28;
  undefined1 local_24;
  undefined1 local_23;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  char local_e;
  char local_d;
  int local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)0x547e51;
  FUN_00405e38(local_2c,PTR_DAT_004d4a90);
  puStack_40 = &LAB_005480fb;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = local_2c + 0x28;
  if (((param_2 != 0) && (puStack_3c = local_2c + 0x28, (*(uint *)(param_2 + 0xc) & 0x100) != 0x100)
      ) && (puStack_3c = local_2c + 0x28, *(int *)(param_2 + 0x30) != 0)) {
    puStack_3c = local_2c + 0x28;
    cVar2 = FUN_0051ca70(param_2,7);
    if (cVar2 == '\0') {
      local_e = '\x01';
      FUN_00405374(&local_28,param_3);
      local_24 = 1;
      local_23 = 1;
      local_20 = 0xffffffff;
      local_18 = 0xffffffff;
      local_1c = 0xffffffff;
      local_14 = 0xffffffff;
      iVar3 = *(int *)(param_1 + 0x14);
      if (*(short *)(iVar3 + 0x62) != 0) {
        (**(code **)(iVar3 + 0x60))(*(undefined4 *)(iVar3 + 100),param_2,&local_e,&local_28);
        if (local_e == '\0') goto LAB_005480df;
      }
      iVar3 = *(int *)(param_1 + 0x14);
      if (*(short *)(iVar3 + 0xa2) != 0) {
        (**(code **)(iVar3 + 0xa0))(*(undefined4 *)(iVar3 + 0xa4),param_2,&local_e,local_2c);
        if (local_e == '\0') goto LAB_005480df;
      }
      cVar2 = FUN_00404544(param_2,DAT_007750d8);
      if (cVar2 == '\0') {
        cVar2 = FUN_00404544(param_2,PTR_PTR_004701fc);
        if (cVar2 == '\0') {
          local_8 = -1;
          local_c = FUN_00406858(*(undefined4 *)(param_1 + 0xc));
          local_d = '\0';
          if (-1 < local_c + -1) {
            iVar5 = 0;
            iVar3 = local_c;
            do {
              if (param_2 == *(int *)(*(int *)(*(int *)(param_1 + 0xc) + iVar5 * 4) + 8)) {
                local_d = '\x01';
                local_8 = iVar5;
                break;
              }
              iVar5 = iVar5 + 1;
              iVar3 = iVar3 + -1;
            } while (iVar3 != 0);
          }
          if (local_8 == -1) {
            FUN_00406a34(param_1 + 0xc,PTR_DAT_0052ef08,1,local_c + 1);
            local_c = FUN_00406858(*(undefined4 *)(param_1 + 0xc));
            local_8 = local_c + -1;
            uVar4 = FUN_00548cf8(PTR_PTR_0052ddb4,1,param_1,param_2);
            *(undefined4 *)(*(int *)(param_1 + 0xc) + local_8 * 4) = uVar4;
          }
          if (local_d == '\0') {
            iVar3 = *(int *)(*(int *)(param_1 + 0xc) + local_8 * 4);
            if (*(int *)(*(int *)(iVar3 + 8) + 0x30) != 0) {
              FUN_00548da0(iVar3,param_2,local_2c);
            }
            iVar3 = FUN_00406858(*(undefined4 *)(param_1 + 0xc));
            if ((local_8 < iVar3) &&
               (*(int *)(*(int *)(*(int *)(param_1 + 0xc) + local_8 * 4) + 0x10) == 0)) {
              FUN_00414340(*(int *)(param_1 + 0xc) + local_8 * 4);
              FUN_00406a34(param_1 + 0xc,PTR_DAT_0052ef08,1,local_8);
            }
          }
          else {
            iVar3 = *(int *)(*(int *)(param_1 + 0xc) + local_8 * 4);
            iVar5 = *(int *)(iVar3 + 0x10);
            if ((iVar5 != 0) && (*(char *)(iVar5 + 0x68) != '\0')) {
              FUN_00414340(iVar3 + 0x10);
              iVar3 = *(int *)(*(int *)(param_1 + 0xc) + local_8 * 4);
              if (*(int *)(*(int *)(iVar3 + 8) + 0x30) != 0) {
                FUN_00548da0(iVar3,param_2,local_2c);
              }
            }
          }
        }
        else {
          iVar3 = FUN_00532644(PTR_PTR_0052e690,1,param_2);
          if (local_28 == 0) {
            FUN_0056e244(*(undefined4 *)(iVar3 + 0xc0),&DAT_00548128);
          }
          else {
            FUN_0056e244(*(undefined4 *)(iVar3 + 0xc0),local_28);
          }
          FUN_0053b478(iVar3);
          uVar4 = FUN_00460b1c(param_2);
          FUN_00530af4(uVar4,1,0);
        }
      }
      else {
        iVar3 = FUN_004c9764(PTR_PTR_004c9530,1,param_2);
        FUN_0056e244(*(undefined4 *)(iVar3 + 0x30),s_GROUPBOX_00548114);
      }
    }
  }
LAB_005480df:
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_00548102;
  puStack_40 = (undefined1 *)0x5480fa;
  FUN_00405f08(local_2c,PTR_DAT_004d4a90,puVar1);
  return;
}

