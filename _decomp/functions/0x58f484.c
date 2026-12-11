// rea decompile_all
// name: FUN_0058f484
// address: 0x58f484
// body: available
// range: 0x58f484-0x58f542 inclusive
// range: 0x58f559-0x58f5b4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58f4c8 (push 0x58f5d2 followed by fs-segment stack chaining); handler 0x58f5d2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58f4df (push 0x58f5b5 followed by fs-segment stack chaining); handler 0x58f5b5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58f514 (push 0x58f543 followed by fs-segment stack chaining); handler 0x58f543 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0058f484(int *param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_14;
  int local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)0x58f49b;
  local_c = param_2;
  local_8 = param_1;
  FUN_00584910(param_1[0xf]);
  puStack_18 = (undefined1 *)0x58f4a6;
  (**(code **)(*(int *)local_8[0xe] + 8))();
  puStack_18 = (undefined1 *)0x100;
  puStack_1c = (undefined1 *)0x58f4ba;
  local_10 = FUN_0059037c(PTR_PTR_0058605c,1,local_c);
  puStack_1c = &LAB_0058f5d2;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  *(int **)(local_10 + 4) = local_8;
  puStack_28 = &LAB_0058f5b5;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_30 = (undefined1 *)0x58f4ea;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  cVar2 = FUN_005907ac(local_10);
  if (cVar2 == '\0') {
    puStack_30 = (undefined1 *)0x58f564;
    FUN_0058f5ec(local_8,local_10);
    puVar1 = puStack_24;
    *(undefined1 *)(local_8 + 0x18) = *(undefined1 *)(local_10 + 0x24);
    local_8[0x17] = *(int *)(local_10 + 0x28);
    local_8[0x14] = *(int *)(local_10 + 8);
    local_8[0x15] = *(int *)(local_10 + 0xc);
    *(undefined2 *)(local_8 + 0x16) = *(undefined2 *)(local_10 + 0x10);
    *in_FS_OFFSET = uStack_2c;
    puStack_24 = &LAB_0058f5bc;
    puStack_28 = (undefined1 *)0x58f5aa;
    uStack_2c = (**(code **)*local_c)(local_c,(undefined4 *)*local_c,puVar1);
    puStack_30 = (undefined1 *)0x58f5b4;
    FUN_0058efb0(local_8);
    return;
  }
  puStack_30 = (undefined1 *)0x0;
  puStack_34 = (undefined1 *)0x0;
  uStack_38 = 0x58f4fa;
  FUN_0042bae8(local_c);
  puStack_30 = (undefined1 *)0x58f506;
  local_14 = FUN_0040437c(PTR_PTR_00426a34,1);
  puStack_34 = &LAB_0058f543;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0042c2c4(local_14,local_c);
  (**(code **)(*local_8 + 0x4c))(local_8,local_14);
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_0058f54a;
  puStack_34 = (undefined1 *)0x58f542;
  FUN_004043ac(local_14,uStack_38,puVar1);
  return;
}

