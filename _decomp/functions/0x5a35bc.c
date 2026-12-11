// rea decompile_all
// name: FUN_005a35bc
// address: 0x5a35bc
// body: available
// range: 0x5a35bc-0x5a3601 inclusive
// range: 0x5a398d-0x5a39eb inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5a35df (push 0x5a39ec followed by fs-segment stack chaining); handler 0x5a39ec lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005a35bc(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  int *in_FS_OFFSET;
  int iStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_28;
  undefined1 local_24;
  undefined4 local_20;
  undefined1 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_18 = 0;
  puStack_34 = &LAB_005a39ec;
  iStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_38;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_004052dc(param_3);
  switch(local_c) {
  case 0x2714:
    FUN_004077e0(PTR_PTR_00786580,local_10);
    break;
  case 0x2719:
    FUN_004077e0(PTR_PTR_007869d0,local_10);
    break;
  case 0x271d:
    FUN_004077e0(uRam00786d78,local_10);
    break;
  case 0x271e:
    FUN_004077e0(PTR_PTR_00786a80,local_10);
    break;
  case 0x2726:
    FUN_004077e0(uRam00787144,local_10);
    break;
  case 0x2728:
    FUN_004077e0(PTR_PTR_007875f8,local_10);
    break;
  case 0x2733:
    FUN_004077e0(PTR_PTR_007875f4,local_10);
    break;
  case 0x2734:
    FUN_004077e0(uRam007868f0,local_10);
    break;
  case 0x2735:
    FUN_004077e0(PTR_PTR_00786f34,local_10);
    break;
  case 0x2736:
    FUN_004077e0(uRam00787340,local_10);
    break;
  case 0x2737:
    FUN_004077e0(PTR_PTR_00786fb0,local_10);
    break;
  case 0x2738:
    FUN_004077e0(PTR_PTR_007864c4,local_10);
    break;
  case 0x2739:
    FUN_004077e0(uRam00786814,local_10);
    break;
  case 0x273a:
    FUN_004077e0(PTR_PTR_00786510,local_10);
    break;
  case 0x273b:
    FUN_004077e0(PTR_PTR_00786c04,local_10);
    break;
  case 0x273c:
    FUN_004077e0(uRam00786e44,local_10);
    break;
  case 0x273d:
    FUN_004077e0(PTR_PTR_00787060,local_10);
    break;
  case 0x273e:
    FUN_004077e0(uRam00787118,local_10);
    break;
  case 0x273f:
    FUN_004077e0(uRam00786e84,local_10);
    break;
  case 0x2740:
    FUN_004077e0(uRam00787524,local_10);
    break;
  case 0x2741:
    FUN_004077e0(uRam00786564,local_10);
    break;
  case 0x2742:
    FUN_004077e0(PTR_PTR_00786910,local_10);
    break;
  case 0x2743:
    FUN_004077e0(PTR_PTR_00786784,local_10);
    break;
  case 0x2744:
    FUN_004077e0(uRam00786a18,local_10);
    break;
  case 0x2745:
    FUN_004077e0(PTR_PTR_00787538,local_10);
    break;
  case 0x2746:
    FUN_004077e0(uRam00786ff4,local_10);
    break;
  case 0x2747:
    FUN_004077e0(uRam00787214,local_10);
    break;
  case 0x2748:
    FUN_004077e0(uRam00787568,local_10);
    break;
  case 0x2749:
    FUN_004077e0(PTR_PTR_00786c00,local_10);
    break;
  case 0x274a:
    FUN_004077e0(PTR_PTR_00786a08,local_10);
    break;
  case 0x274b:
    FUN_004077e0(PTR_PTR_007872f0,local_10);
    break;
  case 0x274c:
    FUN_004077e0(uRam007870f4,local_10);
    break;
  case 0x274d:
    FUN_004077e0(uRam007868a8,local_10);
    break;
  case 0x274e:
    FUN_004077e0(PTR_PTR_00786db8,local_10);
    break;
  case 0x274f:
    FUN_004077e0(PTR_PTR_00786a04,local_10);
    break;
  case 0x2750:
    FUN_004077e0(uRam0078733c,local_10);
    break;
  case 0x2751:
    FUN_004077e0(PTR_PTR_007871d8,local_10);
    break;
  case 0x2752:
    FUN_004077e0(uRam0078708c,local_10);
  }
  FUN_004077e0(PTR_PTR_007864bc,&local_18);
  local_28 = local_c;
  local_24 = 0;
  local_20 = *local_10;
  local_1c = 0xb;
  FUN_00599008(local_18,&local_28,1);
  FUN_00405330(local_10,local_14);
  puVar1 = puStack_34;
  *in_FS_OFFSET = (int)&local_14;
  puStack_34 = &LAB_005a39f3;
  iStack_38 = 0x5a39eb;
  FUN_00405300(&local_18,2,puVar1);
  return;
}

