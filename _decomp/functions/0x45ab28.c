// rea decompile_all
// name: FUN_0045ab28
// address: 0x45ab28
// body: available
// range: 0x45ab28-0x45abf4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


char FUN_0045ab28(int param_1,undefined1 param_2,int param_3,undefined4 *param_4)

{
  int iVar1;
  int3 iVar3;
  uint uVar2;
  char local_e;
  undefined4 local_d;
  undefined4 uStack_9;
  undefined1 local_5;
  
  local_d = *param_4;
  uStack_9 = param_4[1];
  local_e = '\0';
  local_5 = param_2;
  if (*(short *)(param_1 + 0x13a) != 0) {
    (**(code **)(param_1 + 0x138))
              (*(undefined4 *)(param_1 + 0x13c),param_1,param_2,&local_e,&local_d,param_3);
  }
  if (local_e == '\0') {
    *(int *)(param_1 + 0xa4) = *(int *)(param_1 + 0xa4) + param_3;
    while (uVar2 = (int)*(uint *)(param_1 + 0xa4) >> 0x1f,
          0x77 < (int)((*(uint *)(param_1 + 0xa4) ^ uVar2) - uVar2)) {
      iVar1 = *(int *)(param_1 + 0xa4);
      uVar2 = *(uint *)(param_1 + 0xa4);
      *(uint *)(param_1 + 0xa4) = ((uVar2 ^ (int)uVar2 >> 0x1f) - ((int)uVar2 >> 0x1f)) + -0x78;
      iVar3 = (int3)((int)uVar2 >> 0x1f);
      if (iVar1 < 0) {
        if (*(int *)(param_1 + 0xa4) != 0) {
          *(int *)(param_1 + 0xa4) = -*(int *)(param_1 + 0xa4);
        }
        local_e = FUN_004045b4(param_1,CONCAT31(iVar3,local_5),&local_d);
      }
      else {
        local_e = FUN_004045b4(param_1,CONCAT31(iVar3,local_5),&local_d);
      }
    }
  }
  return local_e;
}

