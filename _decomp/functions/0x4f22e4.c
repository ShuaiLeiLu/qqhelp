// rea decompile_all
// name: FUN_004f22e4
// address: 0x4f22e4
// body: available
// range: 0x4f22e4-0x4f23ff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f22e4(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  LRESULT LVar3;
  BOOL BVar4;
  undefined1 local_4c [16];
  undefined4 local_3c;
  int local_38;
  int local_34;
  undefined4 local_30;
  char local_1c;
  undefined1 local_18 [16];
  
  FUN_0056cddc(*(undefined4 *)(param_1 + 0x54),&local_3c);
  uVar1 = FUN_004f2e34(param_1);
  FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x1c),local_18,*(undefined4 *)(param_1 + 0x20));
  FUN_0050ef70(*(undefined4 *)(param_1 + 0x6c),&local_3c,1,0,0,0,
               *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),param_1 + 0x24,local_18,uVar1);
  uVar1 = FUN_0056d940(*(undefined4 *)(param_1 + 0x6c));
  iVar2 = FUN_00566eac(uVar1,s_TRACKBAR_004f2408);
  *(int *)(param_1 + 0x7c) = iVar2;
  if (-1 < iVar2) {
    FUN_004f2414(param_1);
    LVar3 = SendMessageA(*(HWND *)(param_1 + 0x54),0x400,0,0);
    FUN_004f2914(param_1,LVar3);
    BVar4 = IsWindowEnabled(*(HWND *)(param_1 + 0x54));
    if (BVar4 == 0) {
      if (local_1c == '\0') {
        FUN_00512b44(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),local_30);
      }
      else {
        FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x1c),local_4c,*(undefined4 *)(param_1 + 0x20));
        FUN_00407c24(local_4c,local_38 + *(int *)(param_1 + 0x24),
                     local_34 + *(int *)(param_1 + 0x28));
        FUN_005128fc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),0,0,0xff00ff,
                     *(undefined4 *)PTR_DAT_007874e8,*(undefined4 *)(PTR_DAT_007874e8 + 4),local_4c,
                     local_3c);
      }
    }
  }
  return;
}

