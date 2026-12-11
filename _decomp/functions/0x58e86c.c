// rea decompile_all
// name: FUN_0058e86c
// address: 0x58e86c
// body: available
// range: 0x58e86c-0x58e923 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58e88c (push 0x58e924 followed by fs-segment stack chaining); handler 0x58e924 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0058e86c(int *param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar4;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_34 [2];
  undefined4 local_2c [2];
  char local_24 [4];
  undefined1 local_20;
  undefined4 *local_1c;
  undefined1 local_18;
  undefined4 *local_14;
  undefined1 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_44 = local_24 + 0x20;
  local_8 = 0;
  local_c = 0;
  puStack_48 = &LAB_0058e924;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  cVar3 = (**(code **)(*param_1 + 0x1c0))(param_1,param_2);
  if (cVar3 != '>') {
    puVar4 = &local_8;
    FUN_004077e0(&PTR_DAT_00589004,&local_c);
    uVar2 = local_c;
    local_20 = 2;
    local_24[0] = cVar3;
    local_2c[0] = FUN_0059072c(param_2);
    local_1c = local_2c;
    local_18 = 0x10;
    local_34[0] = FUN_00590770(param_2);
    local_14 = local_34;
    local_10 = 0x10;
    FUN_0040e878(uVar2,local_24,2,puVar4);
    (**(code **)(*param_1 + 0xc))(param_1,param_1,3,local_8);
  }
  puVar1 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &LAB_0058e92b;
  puStack_48 = (undefined1 *)0x58e923;
  FUN_00405300(&local_c,2,puVar1);
  return;
}

