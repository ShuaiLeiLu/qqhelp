// rea decompile_all
// name: FUN_00424170
// address: 0x424170
// body: available
// range: 0x424170-0x4241e9 inclusive
// range: 0x424232-0x424447 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x424199 (push 0x424448 followed by fs-segment stack chaining); handler 0x424448 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00424170(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  short sVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 extraout_DX;
  int extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined2 uVar5;
  undefined2 uStack_46;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined1 *local_2c;
  undefined1 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  puStack_40 = &LAB_00424448;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  local_8 = param_3;
  local_c = (undefined4 *)FUN_00423d78(param_1,param_2,DAT_00424458);
  if (local_c == (undefined4 *)0x0) {
    FUN_00423d4c(param_2);
  }
  else {
    local_10 = FUN_004244f4(*(undefined4 *)*local_c);
    puVar1 = *(undefined1 **)*local_c;
    switch(*puVar1) {
    default:
      local_2c = puVar1 + 1;
      local_28 = 4;
      FUN_004125d8(PTR_DAT_00423cbc,1,PTR_PTR_00786a9c,0,(short)&local_2c);
      FUN_00404c50();
      break;
    case 1:
    case 2:
    case 9:
      if (*(int *)(local_10 + 1) < *(int *)(local_10 + 5)) {
        uVar4 = FUN_00424108();
        FUN_00424860(param_1,local_c,uVar4);
      }
      else {
        uVar4 = FUN_00424108();
        FUN_00424860(param_1,local_c,uVar4);
      }
      break;
    case 3:
      sVar2 = FUN_00421980(local_8);
      if (sVar2 == 0x100) {
        FUN_00421a48(local_8,&local_18);
        FUN_004248e0(param_1,local_c,local_18);
      }
      else {
        sVar2 = FUN_00421980(local_8);
        if (sVar2 == 0xb) {
          FUN_0041dad4(local_8);
          iVar3 = FUN_00403500();
          if (extraout_EDX < 0) {
            iVar3 = -iVar3;
          }
          FUN_00424860(param_1,local_c,iVar3);
        }
        else {
          uVar4 = FUN_00424108();
          FUN_00424860(param_1,local_c,uVar4);
        }
      }
      break;
    case 4:
      FUN_0041dad4(local_8);
      FUN_00425150(param_1,local_c);
      break;
    case 5:
    case 10:
      FUN_00421a48(local_8,&local_20);
      FUN_00424e34(param_1,local_c,local_20);
      break;
    case 6:
      sVar2 = FUN_00421980(local_8);
      if (sVar2 == 3) {
        uVar4 = FUN_0041c184(local_8);
        FUN_00424860(param_1,local_c,uVar4);
      }
      else {
        FUN_00421a48(local_8,&local_1c);
        FUN_00424b64(param_1,local_c,local_1c);
      }
      break;
    case 0xb:
      FUN_00421a8c(local_8,&local_24);
      FUN_00424f48(param_1,local_c,local_24);
      break;
    case 0xc:
      FUN_004253b0(param_1,local_c,local_8);
      break;
    case 0x10:
      uVar5 = (undefined2)((int)register0x00000010 + -4);
      uStack_46 = (undefined2)((uint)((int)register0x00000010 + -4) >> 0x10);
      uVar4 = FUN_00424108();
      FUN_00425490(param_1,local_c,CONCAT22(uStack_46,uVar5),uVar4,extraout_DX);
      break;
    case 0x11:
      FUN_00422750(&local_14,local_8,puVar1);
      FUN_00424860(param_1,local_c,local_14);
    }
  }
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_0042444f;
  puStack_40 = (undefined1 *)0x42443a;
  FUN_004059e8(&local_24,uStack_44,puVar1);
  puStack_40 = (undefined1 *)0x424447;
  FUN_00405300(&local_20,3);
  return;
}

