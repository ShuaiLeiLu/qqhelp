// rea decompile_all
// name: FUN_004c8524
// address: 0x4c8524
// body: available
// range: 0x4c8524-0x4c870d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c8524(int param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  if (*(char *)(DAT_0078cb30 + 0x55) == '\0') {
    FUN_00407b64(0,0,0,param_2,0);
  }
  else {
    cVar1 = FUN_004c668c(DAT_0078cb30);
    if (cVar1 == '\0') {
      cVar1 = *(char *)(param_1 + 0x22c);
      if (cVar1 == '\0') {
        uVar3 = *(undefined4 *)(*(int *)(DAT_0077ad90 + 0xc) + 0x14);
        uVar4 = FUN_004c8bb8(uVar3,2);
        uVar5 = FUN_004c8bb8(uVar3,3);
        uVar6 = FUN_004c8bb8(uVar3,0);
        uVar3 = FUN_004c8bb8(uVar3,1);
        FUN_00407b64(uVar3,uVar6,uVar5,param_2,uVar4);
      }
      else if (cVar1 == '\x01') {
        uVar3 = *(undefined4 *)(*(int *)(DAT_0077ad90 + 0x10) + 0x14);
        uVar4 = FUN_004c8bb8(uVar3,2);
        uVar5 = FUN_004c8bb8(uVar3,3);
        uVar6 = FUN_004c8bb8(uVar3,0);
        uVar3 = FUN_004c8bb8(uVar3,1);
        FUN_00407b64(uVar3,uVar6,uVar5,param_2,uVar4);
      }
      else if (cVar1 == '\x02') {
        uVar3 = *(undefined4 *)(*(int *)(DAT_0077ad90 + 0x18) + 0x14);
        uVar4 = FUN_004c8bb8(uVar3,2);
        uVar5 = FUN_004c8bb8(uVar3,3);
        uVar6 = FUN_004c8bb8(uVar3,0);
        uVar3 = FUN_004c8bb8(uVar3,1);
        FUN_00407b64(uVar3,uVar6,uVar5,param_2,uVar4);
      }
      else if (cVar1 == '\x03') {
        uVar3 = *(undefined4 *)(*(int *)(DAT_0077ad90 + 0x14) + 0x14);
        uVar4 = FUN_004c8bb8(uVar3,2);
        uVar5 = FUN_004c8bb8(uVar3,3);
        uVar6 = FUN_004c8bb8(uVar3,0);
        uVar3 = FUN_004c8bb8(uVar3,1);
        FUN_00407b64(uVar3,uVar6,uVar5,param_2,uVar4);
        return;
      }
    }
    else {
      cVar1 = FUN_004c9038(param_1);
      if (cVar1 == '\0') {
        FUN_00407b64(0,0,0,param_2,0);
      }
      else {
        iVar2 = FUN_004c79e4(param_1,3);
        uVar3 = FUN_0043db50(0,iVar2 + -1);
        iVar2 = FUN_004c79e4(param_1,2);
        uVar4 = FUN_0043db50(0,iVar2 + -1);
        iVar2 = FUN_004c79e4(param_1,1);
        uVar5 = FUN_0043db50(0,iVar2 + -1);
        iVar2 = FUN_004c79e4(param_1,0);
        uVar6 = FUN_0043db50(0,iVar2 + -1);
        FUN_00407b64(uVar6,uVar5,uVar4,param_2,uVar3);
      }
    }
  }
  return;
}

