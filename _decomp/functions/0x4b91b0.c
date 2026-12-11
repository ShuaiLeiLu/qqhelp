// rea decompile_all
// name: FUN_004b91b0
// address: 0x4b91b0
// body: available
// range: 0x4b91b0-0x4b9299 inclusive
// range: 0x4b92b6-0x4b933e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_004b91b0(int *param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  undefined2 extraout_var;
  undefined1 local_24;
  undefined1 local_23 [8];
  int local_1b;
  int local_17;
  undefined1 uStack_13;
  undefined1 uStack_12;
  char cStack_11;
  
  FUN_00408b1c(param_1 + 0x17,0xc);
  local_24 = 0;
  param_1[0x16] = (int)param_2;
  FUN_0042bcf4(param_2,local_23,8);
  cVar1 = FUN_0040c8e0(local_23,&DAT_0077a8e4,8);
  if (cVar1 != '\0') {
    iVar2 = FUN_004b899c(param_1);
    param_1[0x20] = iVar2;
    cVar1 = FUN_004b897c(param_1,DAT_004b9340);
    if (cVar1 != '\0') {
      *(byte *)(param_1 + 0x17) = *(byte *)(param_1 + 0x17) | 1;
      FUN_004b9a94(param_1);
      FUN_00403188(param_1[0x1c],&local_1b,0xd);
      FUN_004b8788(&local_1b,2);
      if ((local_1b != 0) && (local_17 != 0)) {
        param_1[0x18] = local_1b;
        (**(code **)(*param_1 + 0x34))(param_1,local_17);
        if (cStack_11 == '\0') {
          *(undefined1 *)((int)param_1 + 0x67) = 2;
        }
        else {
          *(undefined1 *)((int)param_1 + 0x67) = 0;
        }
        *(undefined1 *)((int)param_1 + 0x65) = uStack_13;
        *(undefined1 *)((int)param_1 + 0x66) = 1;
        switch(uStack_12) {
        case 0:
          *(undefined1 *)(param_1 + 0x19) = 2;
          break;
        default:
          *(undefined1 *)(param_1 + 0x19) = 0;
          break;
        case 2:
          *(undefined1 *)(param_1 + 0x19) = 4;
          *(undefined1 *)((int)param_1 + 0x66) = 3;
          break;
        case 3:
          *(undefined1 *)(param_1 + 0x19) = 1;
          break;
        case 4:
          *(undefined1 *)(param_1 + 0x19) = 3;
          break;
        case 6:
          *(undefined1 *)(param_1 + 0x19) = 5;
          *(undefined1 *)((int)param_1 + 0x66) = 4;
        }
        do {
          iVar2 = FUN_004b899c(param_1);
          param_1[0x20] = iVar2;
          cVar1 = FUN_004b897c(param_1,DAT_004b9344);
          if (cVar1 != '\0') {
            FUN_004b9a94(param_1);
            break;
          }
          (**(code **)(*param_2 + 0x14))(param_2,param_1[0x1e] + 4,CONCAT22(extraout_var,1));
          cVar1 = FUN_004b897c(param_1,DAT_004b9348);
        } while (cVar1 == '\0');
        FUN_00402f10(param_1[0x1c]);
        local_24 = 1;
      }
    }
  }
  return local_24;
}

