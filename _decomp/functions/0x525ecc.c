// rea decompile_all
// name: FUN_00525ecc
// address: 0x525ecc
// body: available
// range: 0x525ecc-0x52610d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00525ecc(undefined4 param_1,int *param_2,int param_3,undefined4 param_4,int *param_5,
                 int param_6)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined4 uVar5;
  undefined1 local_3c [16];
  undefined1 local_2c [16];
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_10 = *param_2;
  local_c = param_2[1];
  local_8 = param_1;
  local_14 = FUN_004b5f40(param_5);
  local_18 = FUN_004b5f78(param_5);
  iVar1 = (short)param_5[7] + -1;
  if (iVar1 < param_3) {
    param_3 = iVar1;
  }
  local_1c = param_3 * local_14;
  if (local_c < 0) {
    iVar1 = -local_c;
  }
  else {
    iVar1 = 0;
  }
  if (local_10 < 0) {
    iVar3 = -local_10;
  }
  else {
    iVar3 = 0;
  }
  if (*param_5 == 0) {
    if ((param_5[10] != 0) && ((short)param_5[7] != 0)) {
      if (*(short *)((int)param_5 + 0x1e) < 1) {
        if (param_6 == 1) {
          iVar2 = local_c + iVar1;
          FUN_00407b64(local_1c + iVar3 + param_5[3],param_5[4] + iVar1,
                       local_1c + iVar3 + param_5[3] + local_14 + -1,local_2c,
                       param_5[4] + iVar1 + local_18 + -1);
          FUN_0051547c(local_8,*(undefined4 *)(param_5[10] + 0x7a80),local_10 + iVar3,1,param_4,
                       0xff00ff,local_2c,iVar2);
        }
        else {
          uVar5 = *(undefined4 *)(param_5[10] + 0x7a80);
          FUN_00407b64(local_1c + iVar3 + param_5[3],param_5[4] + iVar1,
                       local_1c + iVar3 + param_5[3] + local_14 + -1,local_2c,
                       param_5[4] + iVar1 + local_18 + -1);
          FUN_005128fc(local_8,local_10 + iVar3,local_c + iVar1,0xff00ff,0,0x3fe00000,local_2c,uVar5
                      );
        }
      }
      else {
        uVar5 = *(undefined4 *)(param_5[10] + 0x7a80);
        FUN_00407b64(local_1c + iVar3 + param_5[3],param_5[4] + iVar1,
                     local_1c + local_14 + -1 + iVar3 + param_5[3],local_2c,
                     local_18 + -1 + iVar1 + param_5[4]);
        puVar4 = local_2c;
        FUN_00407b64(local_10 + iVar3,local_c + iVar1,local_10 + local_14 + -1 + iVar3,local_3c,
                     local_c + local_18 + iVar1 + -1);
        FUN_0052763c(local_3c,puVar4,local_8,param_5,param_6,uVar5);
      }
    }
  }
  else {
    iVar2 = (**(code **)(*(int *)*param_5 + 0x2c))();
    if (param_5[5] <= iVar2) {
      iVar2 = (**(code **)(*(int *)*param_5 + 0x20))();
      if (param_5[6] <= iVar2) {
        iVar2 = *param_5;
        FUN_00407b64(local_1c + iVar3 + param_5[3],param_5[4] + iVar1,
                     local_1c + local_14 + -1 + iVar3 + param_5[3],local_2c,
                     local_18 + -1 + iVar1 + param_5[4]);
        puVar4 = local_2c;
        FUN_00407b64(local_10 + iVar3,local_c + iVar1,local_10 + local_14 + -1 + iVar3,local_3c,
                     local_c + local_18 + iVar1 + -1);
        FUN_0052763c(local_3c,puVar4,local_8,param_5,param_6,iVar2);
      }
    }
  }
  return;
}

