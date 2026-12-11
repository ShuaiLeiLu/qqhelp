// rea decompile_all
// name: FUN_0057adac
// address: 0x57adac
// body: available
// range: 0x57adac-0x57aeb1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0057adac(int param_1,int param_2,uint param_3)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  
  if ((((param_1 == 0) || (*(int *)(param_1 + 0x1c) == 0)) || (param_2 == 0)) ||
     ((*(int *)(*(int *)(param_1 + 0x1c) + 0x18) == 2 ||
      ((*(int *)(*(int *)(param_1 + 0x1c) + 0x18) == 1 &&
       (*(int *)(*(int *)(param_1 + 0x1c) + 4) != 0x2a)))))) {
    uVar3 = 0xfffffffe;
  }
  else {
    iVar2 = *(int *)(param_1 + 0x1c);
    if (*(int *)(iVar2 + 0x18) != 0) {
      uVar3 = FUN_0058121c(*(undefined4 *)(param_1 + 0x30),param_2,param_3,param_3,0);
      *(undefined4 *)(param_1 + 0x30) = uVar3;
    }
    if (param_3 < 3) {
      uVar3 = 0;
    }
    else {
      if (*(uint *)(iVar2 + 0x2c) < param_3) {
        param_3 = *(uint *)(iVar2 + 0x2c);
      }
      FUN_0057ab38();
      *(uint *)(iVar2 + 0x6c) = param_3;
      *(uint *)(iVar2 + 0x5c) = param_3;
      bVar1 = **(byte **)(iVar2 + 0x38);
      *(uint *)(iVar2 + 0x48) = (uint)bVar1;
      *(uint *)(iVar2 + 0x48) =
           ((uint)bVar1 << ((byte)*(undefined4 *)(iVar2 + 0x58) & 0x1f) ^
           (uint)*(byte *)(*(int *)(iVar2 + 0x38) + 1)) & *(uint *)(iVar2 + 0x54);
      for (uVar4 = 0; uVar4 <= param_3 - 3; uVar4 = uVar4 + 1) {
        uVar5 = (*(int *)(iVar2 + 0x48) << ((byte)*(undefined4 *)(iVar2 + 0x58) & 0x1f) ^
                (uint)*(byte *)(*(int *)(iVar2 + 0x38) + 2 + uVar4)) & *(uint *)(iVar2 + 0x54);
        *(uint *)(iVar2 + 0x48) = uVar5;
        *(undefined2 *)(*(int *)(iVar2 + 0x40) + (*(uint *)(iVar2 + 0x34) & uVar4) * 2) =
             *(undefined2 *)(*(int *)(iVar2 + 0x44) + uVar5 * 2);
        *(short *)(*(int *)(iVar2 + 0x44) + *(int *)(iVar2 + 0x48) * 2) = (short)uVar4;
      }
      uVar3 = 0;
    }
  }
  return uVar3;
}

