// rea decompile_all
// name: FUN_0061d7ac
// address: 0x61d7ac
// body: available
// range: 0x61d7ac-0x61d90f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061d7ac(int param_1)

{
  int *piVar1;
  int iVar2;
  
  FUN_005afdf8(*(undefined4 *)(param_1 + 0x10));
  piVar1 = *(int **)(param_1 + 0x10);
  if (piVar1[0x24] != 0) {
    (**(code **)(*piVar1 + 0x50))(piVar1,0);
  }
  piVar1 = (int *)FUN_005e357c(*(undefined4 *)(param_1 + 0x10));
  (**(code **)(*piVar1 + 0x14))();
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  (**(code **)(**(int **)(iVar2 + 0x54) + 0x44))();
  piVar1 = (int *)FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  (**(code **)(*piVar1 + 0x14))();
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 0x88,&DAT_0061d918);
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 0x90,s_gzip__deflate_0061d924);
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 0x94,s_zh_CN_zh_q_0_9_0061d93c);
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 0xa8,s_Mozilla_5_0__Windows_NT_10_0__Wi_0061d954);
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 0x14,s_keep_alive_0061d9cc);
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 8,s_no_cache_0061d9e0);
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 0x78,s_no_cache_0061d9e0);
  FUN_004052dc(param_1 + 0x38);
  FUN_0061df94(param_1,0);
  *(undefined4 *)(param_1 + 0x24) = 0;
  FUN_004052dc(param_1 + 0x28);
  FUN_004052dc(param_1 + 0x4c);
  *(undefined4 *)(param_1 + 0x50) = 0;
  FUN_004052dc(param_1 + 0x54);
  FUN_004052dc(param_1 + 0x58);
  (**(code **)(**(int **)(param_1 + 0x30) + 0x44))();
  FUN_005c25a0(*(undefined4 *)(param_1 + 0x34));
  FUN_0042bb4c(*(undefined4 *)(param_1 + 0x1c));
  *(undefined4 *)(param_1 + 0x3c) = 0;
  *(undefined4 *)(param_1 + 0x40) = 0;
  *(undefined4 *)(param_1 + 0x44) = 0;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  *(undefined1 *)(param_1 + 0x48) = 0;
  *(undefined1 *)(param_1 + 0x18) = 0;
  *(undefined4 *)(param_1 + 0x5c) = 30000;
  *(undefined4 *)(param_1 + 0x60) = 30000;
  return;
}

