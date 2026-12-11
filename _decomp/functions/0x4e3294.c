// rea decompile_all
// name: FUN_004e3294
// address: 0x4e3294
// body: available
// range: 0x4e3294-0x4e33b4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004e3294(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined1 local_28 [16];
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_8;
  
  if (*(int *)(*(int *)(*(int *)(param_4 + -4) + 0xa4) + 0x4c) != 0) {
    local_8 = param_1;
    FUN_004e3060(*(undefined4 *)(*(int *)(param_4 + -4) + 0xa8),&local_18);
    uVar2 = FUN_0055aa54(&local_18,0);
    uVar3 = FUN_0055aa68(&local_18,0);
    uVar4 = FUN_0056d940(*(undefined4 *)(*(int *)(*(int *)(param_4 + -4) + 0xa8) + 0xc0));
    iVar5 = FUN_00566eac(uVar4,s_MDIAREA_004e33c0);
    cVar1 = FUN_0056b7b0(*(undefined4 *)(*(int *)(*(int *)(param_4 + -4) + 0xa8) + 0xc0));
    if ((cVar1 == '\0') && (iVar5 < 0)) {
      uVar6 = GetWindowLongA(*(HWND *)(*(int *)(param_4 + -4) + 0x54),-0x14);
      iVar5 = (uint)((uVar6 & 0x200) == 0x200) * 2;
      iVar7 = iVar5;
      iVar8 = iVar5;
      iVar9 = iVar5;
      uVar4 = FUN_0053c738(*(undefined4 *)(*(int *)(param_4 + -4) + 0xa8));
      FUN_00407b64(0,0,uVar2,local_28,uVar3);
      FUN_005108f8(local_8,local_28,iVar5,uVar4,iVar7,iVar8,iVar9);
    }
    else {
      FUN_0043b8dc(*(undefined4 *)(*(int *)(*(int *)(param_4 + -4) + 0xa4) + 0x4c));
      uVar4 = FUN_00436ed0();
      FUN_00510a34(local_8,0,0,2,local_14,local_18,uVar4,uVar3,uVar2);
    }
  }
  return;
}

