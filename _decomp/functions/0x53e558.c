// rea decompile_all
// name: FUN_0053e558
// address: 0x53e558
// body: available
// range: 0x53e558-0x53e673 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0053e558(int param_1,undefined4 param_2,undefined4 param_3,int param_4,undefined4 param_5,
                 undefined4 param_6,undefined4 *param_7,undefined4 *param_8,int param_9,
                 undefined1 param_10)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 local_25;
  undefined4 uStack_21;
  undefined4 uStack_1d;
  undefined4 uStack_19;
  char local_15;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = *param_7;
  uStack_10 = param_7[1];
  local_25 = *param_8;
  uStack_21 = param_8[1];
  uStack_1d = param_8[2];
  uStack_19 = param_8[3];
  local_c = param_3;
  local_8 = param_2;
  cVar1 = FUN_005606e4(param_4,param_1);
  if (cVar1 != '\0') {
    local_15 = '\x01';
    uVar2 = FUN_0043da8c(param_9,*(undefined4 *)(*(int *)(param_4 + 0x7894) + 8 + param_1 * 300));
    iVar3 = FUN_0043da8c(uVar2,1);
    iVar5 = *(int *)(param_4 + 0x7894) + param_1 * 300;
    uVar4 = iVar3 * 7;
    if (*(int *)(iVar5 + 0x40 + iVar3 * 0x38) == 100) {
      uVar4 = param_1 * 0x4b;
      iVar5 = *(int *)(param_4 + 0x7894);
      if (*(int *)(iVar5 + 0x88 + param_1 * 300) < 0) {
        local_15 = '\0';
      }
      else if (param_9 == 0) {
        iVar3 = *(int *)(*(int *)(param_4 + 0x7894) + 0x88 + param_1 * 300);
        iVar5 = *(int *)(param_4 + 0x788c);
        uVar4 = CONCAT22((short)((uint)(iVar3 * 7) >> 0x10),
                         *(undefined2 *)(iVar5 + 0x22 + iVar3 * 0x38)) & 0xffff0002;
        local_15 = (short)uVar4 != 2;
      }
    }
    if (local_15 == '\0') {
      FUN_0043b8dc(param_6,iVar5,*(int *)(param_4 + 0x7894),&local_14,&local_25,param_9,
                   CONCAT31((int3)(uVar4 >> 8),param_10));
      uVar2 = FUN_00436ed0();
      FUN_0050e894(param_1,local_8,local_c,param_4,uVar2);
    }
    else {
      FUN_0052843c(param_1,CONCAT31((int3)((uint)iVar5 >> 8),param_10),param_9,param_4,param_6,
                   &local_14,&local_25);
    }
  }
  return;
}

