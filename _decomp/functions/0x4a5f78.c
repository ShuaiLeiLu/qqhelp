// rea decompile_all
// name: FUN_004a5f78
// address: 0x4a5f78
// body: available
// range: 0x4a5f78-0x4a60a0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4a5f98 (push 0x4a60a1 followed by fs-segment stack chaining); handler 0x4a60a1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a5f78(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 unaff_EDI;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 local_34;
  undefined1 *local_30;
  undefined4 local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  int iVar6;
  int local_c;
  undefined1 local_8 [4];
  
  local_1c = local_8 + 4;
  iVar2 = 6;
  do {
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  local_20 = &LAB_004a60a1;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_c = 0;
  do {
    iVar2 = 0;
    do {
      iVar6 = 0;
      do {
        iVar5 = 0;
        do {
          iVar4 = 0;
          do {
            iVar3 = 0;
            do {
              local_28 = (undefined1 *)0x4a5fb8;
              FUN_004052dc(local_8 + -0x10);
              local_28 = (undefined1 *)0x4a5fc3;
              FUN_0040d0a8(local_c,&local_20);
              local_28 = local_20;
              local_2c = 0x4a5fd1;
              FUN_0040d0a8(iVar2,&local_24);
              local_2c = local_24;
              local_30 = (undefined1 *)0x4a5fdf;
              FUN_0040d0a8(iVar6,&local_28);
              local_30 = local_28;
              local_34 = 0x4a5fec;
              FUN_0040d0a8(iVar5,&local_2c);
              local_34 = local_2c;
              FUN_0040d0a8(iVar4,&local_30);
              FUN_0040d0a8(iVar3,&local_34);
              FUN_0040565c(local_8 + -0x10,6);
              local_28 = (undefined1 *)0x4a6021;
              FUN_004a5dc0(&local_1c,unaff_EDI);
              local_28 = (undefined1 *)0x4a6039;
              FUN_00405330(param_1 + (uint)(byte)local_1c[0x777a17] * 4,unaff_EDI);
              puVar1 = local_1c;
              iVar3 = iVar3 + 1;
            } while (iVar3 != 2);
            iVar4 = iVar4 + 1;
          } while (iVar4 != 2);
          iVar5 = iVar5 + 1;
        } while (iVar5 != 2);
        iVar6 = iVar6 + 1;
      } while (iVar6 != 2);
      iVar2 = iVar2 + 1;
    } while (iVar2 != 2);
    local_c = local_c + 1;
  } while (local_c != 2);
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_004a60a8;
  local_20 = (undefined1 *)0x4a6098;
  FUN_00405300(&local_34,6,puVar1);
  local_20 = (undefined1 *)0x4a60a0;
  FUN_004052dc(local_8 + -0x10);
  return;
}

