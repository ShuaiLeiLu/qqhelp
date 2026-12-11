// rea decompile_all
// name: FUN_0055931c
// address: 0x55931c
// body: available
// range: 0x55931c-0x559492 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0055931c(int param_1,undefined4 param_2,undefined4 param_3,char *param_4,ushort param_5)

{
  int *piVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar6;
  undefined4 uVar7;
  int local_19 [4];
  char local_9;
  undefined4 local_8;
  
  if ((*(byte *)(param_1 + 0x1c) & 0x10) != 0) {
    return;
  }
  local_8 = param_2;
  cVar2 = FUN_0043697c(*(undefined4 *)(param_1 + 0x210));
  if (cVar2 == '\0') {
    return;
  }
  uVar7 = 0;
  uVar3 = FUN_004963cc(param_3);
  uVar4 = FUN_00460b1c(param_1);
  iVar5 = FUN_0043e4c8(uVar4,uVar3,local_19,uVar7);
  if (iVar5 == 0) {
    return;
  }
  if (local_19[0] == -0x7fffffdd) {
    return;
  }
  cVar2 = FUN_00407c0c(local_19);
  if (cVar2 != '\0') {
    return;
  }
  cVar2 = FUN_00496078(param_3,3);
  if ((cVar2 == '\0') ||
     ((*(char *)(param_1 + 0x238) != '\0' && (cVar2 = FUN_004045b4(param_1), cVar2 == '\0')))) {
    local_9 = '\0';
  }
  else {
    local_9 = '\x01';
  }
  piVar1 = *(int **)(*(int *)(param_1 + 0x210) + 0xc);
  (**(code **)(*piVar1 + 8))(piVar1,*(undefined4 *)(param_1 + 0x68));
  if ((local_9 == '\0') || (cVar2 = FUN_00559494(param_1,param_3,local_19), cVar2 != '\0')) {
    FUN_00435d60(*(undefined4 *)(*(int *)(param_1 + 0x210) + 0xc),
                 *(undefined4 *)(*(int *)(param_1 + 0x68) + 0x18));
    uVar6 = extraout_var_00;
  }
  else {
    cVar2 = FUN_004045b4(param_1);
    if ((cVar2 == '\0') && ((param_5 & 0x10) == 0)) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
    uVar4 = FUN_0056d940(*(undefined4 *)(param_1 + 0x38c));
    uVar3 = FUN_005606ac(uVar4,uVar3);
    FUN_00435d60(*(undefined4 *)(*(int *)(param_1 + 0x210) + 0xc),uVar3);
    uVar6 = extraout_var;
  }
  if ((*(short *)(param_1 + 0x3a2) == 0) ||
     ((**(code **)(param_1 + 0x3a0))
                (*(undefined4 *)(param_1 + 0x3a4),local_8,param_3,param_4,CONCAT22(uVar6,param_5)),
     *param_4 != '\0')) {
    *(undefined1 *)(param_1 + 0x399) = 0;
    FUN_0055703c(param_1,local_8,param_3,param_4,0,param_5);
    *(undefined1 *)(param_1 + 0x399) = 1;
    *param_4 = '\0';
    return;
  }
  return;
}

