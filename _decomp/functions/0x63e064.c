// rea decompile_all
// name: FUN_0063e064
// address: 0x63e064
// body: available
// range: 0x63e064-0x63e0a6 inclusive
// range: 0x63e115-0x63e32f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63e084 (push 0x63e330 followed by fs-segment stack chaining); handler 0x63e330 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0063e064(int param_1,double *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined1 local_30 [4];
  undefined4 uStack_2c;
  undefined8 uStack_28;
  undefined4 local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  undefined4 local_c;
  undefined4 local_8;
  
  local_18 = local_30 + 0x2c;
  iVar5 = 7;
  do {
    local_8 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_1c = &LAB_0063e330;
  local_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_20;
  uStack_28 = (double)CONCAT44(0x63e08e,(undefined4)uStack_28);
  uVar3 = FUN_0063df20(param_1);
  switch(uVar3 & 0x7f) {
  case 0:
    uStack_28 = (double)CONCAT44(0x63e11c,(undefined4)uStack_28);
    uStack_28._4_4_ = FUN_0063e6d0(param_1);
    uStack_28._0_4_ = 0x63e12a;
    FUN_004077e0(PTR_PTR_00787478,&local_18);
    local_20 = *(undefined4 *)(param_1 + 0x34);
    local_1c = (undefined1 *)CONCAT31(local_1c._1_3_,0xb);
    uStack_28 = (double)CONCAT44(uStack_28._4_4_,0x63e143);
    FUN_006341e0(local_18,&local_20,0);
    break;
  case 1:
  case 0x17:
    uStack_28 = (double)CONCAT44(0x63e152,(undefined4)uStack_28);
    FUN_0040dfc4(param_2,&local_34);
    uStack_28 = (double)CONCAT44(0x63e15d,(undefined4)uStack_28);
    FUN_0041fb9c(local_30,local_34);
    uStack_28 = (double)CONCAT44(0x63e167,(undefined4)uStack_28);
    FUN_0063eb38(param_1,local_30);
    break;
  case 2:
    uStack_28 = (double)CONCAT44(0x63e185,(undefined4)uStack_28);
    FUN_0063e9d4(param_1,(int)*(short *)param_2);
    break;
  case 3:
  case 0xe:
    uStack_28 = (double)CONCAT44(0x63e193,(undefined4)uStack_28);
    FUN_0063e91c(param_1,*(undefined4 *)param_2);
    break;
  case 4:
    uStack_28 = (double)CONCAT44(0x63e176,(undefined4)uStack_28);
    FUN_0063e978(param_1,*(undefined2 *)param_2);
    break;
  case 5:
    uStack_28 = (double)CONCAT44(0x63e29d,(undefined4)uStack_28);
    FUN_0063e70c(param_1,*(short *)param_2 != 0);
    break;
  case 6:
    uStack_28 = *param_2;
    uStack_2c = 0x63e28d;
    FUN_0063e764(param_1);
    break;
  case 7:
    uStack_28 = (double)(longlong)ROUND(*param_2 * (double)_DAT_0063e340);
    uStack_2c = 0x63e27c;
    FUN_0063e7bc(param_1);
    break;
  case 8:
    uStack_28 = (double)CONCAT44(0x63e232,(undefined4)uStack_28);
    cVar2 = FUN_0062d0f8(param_2,&local_c);
    if (cVar2 == '\0') {
      uStack_28 = 0.0;
      uStack_2c = 0x63e253;
      FUN_0063e814(param_1);
    }
    else {
      uStack_28 = (double)CONCAT44(local_8,local_c);
      uStack_2c = 0x63e243;
      FUN_0063e814(param_1);
    }
    break;
  case 9:
    uStack_28 = (double)CONCAT44(0x63e1d1,(undefined4)uStack_28);
    FUN_0040fb0c(local_30 + 0x1c);
    uStack_28 = (double)in_ST0;
    uStack_2c = 0x63e1df;
    FUN_0063ea30(param_1);
    break;
  case 10:
    uStack_28 = (double)CONCAT44(0x63e1ac,(undefined4)uStack_28);
    FUN_0040fb0c(local_30 + 0x1c);
    uStack_28 = (double)in_ST0;
    uStack_2c = 0x63e1ba;
    FUN_0063ea88(param_1);
    break;
  case 0xb:
    uStack_28 = (double)(longlong)ROUND(*param_2);
    uStack_2c = 0x63e1ff;
    FUN_0040fb48(&local_20);
    uStack_28 = (double)CONCAT44(0x63e207,(undefined4)uStack_28);
    FUN_0040fb0c(&local_20);
    uStack_28 = (double)in_ST0;
    uStack_2c = 0x63e215;
    FUN_0063eae0(param_1);
    break;
  default:
    uStack_28 = (double)CONCAT44(0x63e2de,(undefined4)uStack_28);
    uStack_28._4_4_ = FUN_0063e6d0(param_1);
    uStack_28._0_4_ = 0x63e2ec;
    FUN_004077e0(PTR_PTR_00786690,&local_3c);
    local_20 = *(undefined4 *)(param_1 + 0x34);
    local_1c = (undefined1 *)CONCAT31(local_1c._1_3_,0xb);
    uStack_28 = (double)CONCAT44(uStack_28._4_4_,0x63e305);
    FUN_006341e0(local_3c,&local_20,0);
    break;
  case 0xf:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x1e:
  case 0x1f:
    uStack_28 = (double)CONCAT44(0x63e2ca,(undefined4)uStack_28);
    uVar4 = FUN_0040ddbc(param_2);
    uStack_28 = (double)CONCAT44(0x63e2d5,(undefined4)uStack_28);
    FUN_0063dffc(param_1,param_2,uVar4);
    break;
  case 0x10:
    uStack_28 = (double)CONCAT44(0x63e2a9,(undefined4)uStack_28);
    FUN_0040dfc4(param_2,&local_38);
    uStack_28 = (double)CONCAT44(0x63e2b3,(undefined4)uStack_28);
    FUN_0063ec90(param_1,local_38);
    break;
  case 0x16:
    uStack_28 = (double)CONCAT44(0x63e2c1,(undefined4)uStack_28);
    FUN_0041f948(param_1 + 0x18,0,1);
    break;
  case 0x24:
    uStack_28 = (double)CONCAT44(0x63e223,(undefined4)uStack_28);
    FUN_0063e8c4(param_1,param_2);
    break;
  case 0x25:
    uStack_28 = (double)CONCAT44(0x63e261,(undefined4)uStack_28);
    FUN_0063e86c(param_1,param_2);
  }
  puVar1 = local_1c;
  *in_FS_OFFSET = uStack_28._4_4_;
  local_1c = &LAB_0063e337;
  local_20 = 0x63e31f;
  FUN_00405300(&local_3c,3,puVar1);
  local_20 = 0x63e327;
  FUN_0041b448(local_30);
  local_20 = 0x63e32f;
  FUN_004052dc(&local_18);
  return;
}

