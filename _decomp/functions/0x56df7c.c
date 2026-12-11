// rea decompile_all
// name: FUN_0056df7c
// address: 0x56df7c
// body: available
// range: 0x56df7c-0x56e02c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0056df7c(int param_1,undefined4 param_2,undefined4 *param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined2 extraout_var;
  int iVar6;
  undefined4 *puVar7;
  undefined4 local_44 [2];
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 local_14;
  
  uVar4 = *param_3;
  uVar5 = param_3[1];
  cVar1 = FUN_0056e41c(param_1,0,param_3,uVar4,uVar5);
  if (cVar1 != '\0') {
    iVar2 = FUN_0056d940(param_1);
    if (*(char *)(*(int *)(iVar2 + 0x80) + 7) != '\0') {
      local_14 = 2;
      local_44[0] = *(undefined4 *)(param_1 + 0x4c);
      iVar6 = 0;
      local_3c = uVar4;
      local_38 = uVar5;
      iVar2 = FUN_0045d814(param_2);
      if (0 < iVar2) {
        do {
          FUN_0045d7d8(param_2,iVar6);
          cVar1 = FUN_0051cab4();
          if (cVar1 != '\0') {
            iVar3 = FUN_0045d7d8(param_2,iVar6);
            if (*(char *)(iVar3 + 0x57) != '\0') {
              puVar7 = local_44;
              uVar4 = FUN_00408bc8(0,CONCAT22(extraout_var,0x28));
              uVar5 = FUN_0045d7d8(param_2,iVar6);
              FUN_0045b388(uVar5,0xa100,uVar4,puVar7);
            }
          }
          iVar6 = iVar6 + 1;
        } while (iVar6 < iVar2);
      }
    }
  }
  return;
}

