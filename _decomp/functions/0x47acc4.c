// rea decompile_all
// name: FUN_0047acc4
// address: 0x47acc4
// body: available
// range: 0x47acc4-0x47ae2b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0047acc4(int param_1,uint param_2,LPARAM param_3)

{
  int iVar1;
  char cVar2;
  short sVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  char local_14 [4];
  
  uVar5 = 0;
  local_14[0] = '\x01';
  iVar1 = *(int *)(DAT_0078af30 + 0x68);
  if ((iVar1 == 0) || (*(short *)(iVar1 + 0x2aa) == 0)) {
    if (*(short *)(param_1 + 0xf2) != 0) {
      uVar5 = (**(code **)(param_1 + 0xf0))
                        (*(undefined4 *)(param_1 + 0xf4),param_2,param_3,local_14);
    }
  }
  else {
    uVar5 = (**(code **)(iVar1 + 0x2a8))(*(undefined4 *)(iVar1 + 0x2ac),param_2,param_3,local_14);
  }
  if (iVar1 != 0) {
    if ((*(byte *)(iVar1 + 0x1c) & 0x10) != 0) {
      local_14[0] = '\0';
    }
    sVar3 = FUN_00460cb8(iVar1);
    if (((sVar3 == -1) && (*(char *)(iVar1 + 0x57) == '\0')) && (*(int *)(iVar1 + 0x220) == 0)) {
      local_14[0] = '\0';
    }
  }
  if ((local_14[0] != '\0') && ((char)uVar5 == '\0')) {
    if ((iVar1 != 0) &&
       ((cVar2 = FUN_00460e20(iVar1), cVar2 != '\0' && (*(int *)(iVar1 + 0x23c) != 0)))) {
      uVar4 = FUN_00460b1c(iVar1);
      cVar2 = FUN_0047b428(param_1);
      if (cVar2 == '\0') {
        return uVar5;
      }
      uVar5 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x20))
                        (*(int **)(param_1 + 0x4c),uVar4,*(undefined4 *)(iVar1 + 0x23c),param_3,
                         param_2 & 0xffff);
      return uVar5;
    }
    if (*(int *)(param_1 + 0x50) == 0) {
      if (*(char *)(param_1 + 0xa4) == '\0') {
        PostMessageA(*(HWND *)(param_1 + 0x30),0xb01f,param_2 & 0xffff,param_3);
      }
    }
    else {
      uVar4 = *(undefined4 *)(param_1 + 0x30);
      if (*(int *)(param_1 + 0x44) != 0) {
        uVar4 = FUN_00460b1c();
      }
      cVar2 = FUN_0047b428(param_1);
      if (cVar2 != '\0') {
        uVar5 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x20))
                          (*(int **)(param_1 + 0x4c),uVar4,*(undefined4 *)(param_1 + 0x50),param_3,
                           param_2 & 0xffff);
      }
    }
  }
  return uVar5;
}

