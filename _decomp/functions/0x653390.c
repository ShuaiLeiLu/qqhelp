// rea decompile_all
// name: FUN_00653390
// address: 0x653390
// body: available
// range: 0x653390-0x653470 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6533af (push 0x653471 followed by fs-segment stack chaining); handler 0x653471 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00653390(void)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 *puVar7;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  int local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  uStack_10 = 0;
  uStack_14 = 0;
  uStack_18 = 0;
  local_1c = 0;
  puVar6 = (undefined4 *)(in_stack_00000004 + -8);
  puStack_30 = &LAB_00653471;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  FUN_0063f524(*(undefined4 *)(in_stack_00000004 + -4));
  iVar2 = FUN_00429bc8(*puVar6);
  if (-1 < iVar2 + -1) {
    iVar5 = 0;
    do {
      puVar7 = &local_8;
      uVar3 = FUN_0063da48(*puVar6,iVar5);
      FUN_0063ec74(uVar3,&local_1c);
      iVar4 = FUN_0063da48(*puVar6,iVar5);
      uVar3 = FUN_00640668(*(undefined4 *)(in_stack_00000004 + -4),*(undefined4 *)(iVar4 + 0x34));
      FUN_006479d0(uVar3,&local_1c,0,puVar7);
      if (local_c == 0) {
        FUN_00405374(&local_c,local_8);
      }
      else {
        FUN_0040565c(&local_c,3);
      }
      iVar5 = iVar5 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  FUN_0064f894(*(undefined4 *)(in_stack_00000004 + -4),local_c);
  FUN_00641ae4(*(undefined4 *)(in_stack_00000004 + -4));
  puVar1 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00653478;
  puStack_30 = (undefined1 *)0x653463;
  FUN_0041b448(&local_1c,uStack_34,puVar1);
  puStack_30 = (undefined1 *)0x653470;
  FUN_00405300(&local_c,2);
  return;
}

