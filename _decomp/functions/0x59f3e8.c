// rea decompile_all
// name: FUN_0059f3e8
// address: 0x59f3e8
// body: available
// range: 0x59f3e8-0x59f4fe inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x59f413 (push 0x59f4ff followed by fs-segment stack chaining); handler 0x59f4ff lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0059f3e8(int *param_1,undefined4 param_2,undefined4 *param_3,char param_4)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  undefined4 *puVar3;
  undefined4 *in_FS_OFFSET;
  byte bVar4;
  undefined4 auStackY_1814 [1519];
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 local_38;
  undefined4 auStack_34 [3];
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18 [16];
  undefined4 local_8;
  
  bVar4 = 0;
  puStack_48 = local_18 + 0x14;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_8 = 0;
  puStack_4c = &LAB_0059f4ff;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  if (param_4 == '\0') {
    FUN_00405374(&local_8,param_2);
    FUN_00597884(&local_8,&LAB_0059f518,1,&local_1c,1);
    uVar2 = FUN_00599554(local_1c);
    *(undefined1 *)param_3 = uVar2;
    FUN_00597884(&local_8,&LAB_0059f518,1,&local_20,1);
    uVar2 = FUN_00599554(local_20);
    *(undefined1 *)((int)param_3 + 1) = uVar2;
    FUN_00597884(&local_8,&LAB_0059f518,1,&local_24,1);
    uVar2 = FUN_00599554(local_24);
    *(undefined1 *)((int)param_3 + 2) = uVar2;
    FUN_00597884(&local_8,&LAB_0059f518,1,&local_28,1);
    uVar2 = FUN_00599554(local_28);
    *(undefined1 *)((int)param_3 + 3) = uVar2;
  }
  else if (param_4 == '\x01') {
    puStack_48 = local_18 + 0x14;
    FUN_005984a8(param_2,local_18);
    (**(code **)(*param_1 + 0x38))(param_1,local_18,&local_38);
    puVar3 = param_3 + (uint)bVar4 * -2 + 1;
    *param_3 = local_38;
    *puVar3 = *(undefined4 *)(local_18 + (uint)bVar4 * -8 + -0x1c);
    puVar3[(uint)bVar4 * -2 + 1] =
         *(undefined4 *)(local_18 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + -0x18);
    (puVar3 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1] =
         *(undefined4 *)
          ((int)(local_18 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + -0x18) +
          ((uint)bVar4 * -2 + 1) * 4);
  }
  else {
    puStack_48 = local_18 + 0x14;
    FUN_005a2f58(param_1);
  }
  puVar1 = puStack_48;
  *in_FS_OFFSET = uStack_50;
  puStack_48 = &LAB_0059f506;
  puStack_4c = (undefined1 *)0x59f4f6;
  FUN_00405300(&local_28,4,puVar1);
  puStack_4c = (undefined1 *)0x59f4fe;
  FUN_004052dc(&local_8);
  return;
}

