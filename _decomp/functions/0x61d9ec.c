// rea decompile_all
// name: FUN_0061d9ec
// address: 0x61d9ec
// body: available
// range: 0x61d9ec-0x61db2e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0061d9ec(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = FUN_005a3ee8(PTR_PTR_005dfe28,1,0);
  *(int *)(param_1 + 0x10) = iVar2;
  *(undefined2 *)(iVar2 + 0x139) = DAT_0061db30;
  iVar2 = FUN_005a3ee8(PTR_PTR_005daaf0,1,0);
  *(int *)(param_1 + 0x14) = iVar2;
  FUN_005dcab8(*(undefined4 *)(iVar2 + 0x114),DAT_0061db34);
  FUN_005dca84(*(undefined4 *)(*(int *)(param_1 + 0x14) + 0x114),5);
  iVar2 = *(int *)(*(int *)(param_1 + 0x14) + 0x114);
  *(undefined1 *)(iVar2 + 0x16) = 0;
  iVar1 = *(int *)(param_1 + 0x14);
  *(undefined1 *)(iVar2 + 0x1c) = DAT_0061db38;
  *(int *)(iVar1 + 0x144) = param_1;
  *(code **)(iVar1 + 0x140) = FUN_0061d7a0;
  FUN_005e2f98(*(undefined4 *)(param_1 + 0x10),0);
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 0x88,&DAT_0061db44);
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 0x90,s_gzip__deflate_0061db50);
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 0x94,s_zh_CN_zh_q_0_9_0061db68);
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 0xa8,s_Mozilla_5_0__Windows_NT_10_0__Wi_0061db80);
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 0x14,s_keep_alive_0061dbf8);
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 8,s_no_cache_0061dc0c);
  iVar2 = FUN_005e3588(*(undefined4 *)(param_1 + 0x10));
  FUN_00405330(iVar2 + 0x78,s_no_cache_0061dc0c);
  FUN_005ab78c(*(undefined4 *)(param_1 + 0x10),30000);
  FUN_005ab774(*(undefined4 *)(param_1 + 0x10),30000);
  return;
}

