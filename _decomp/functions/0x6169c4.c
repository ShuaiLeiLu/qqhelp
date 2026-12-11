// rea decompile_all
// name: FUN_006169c4
// address: 0x6169c4
// body: available
// range: 0x6169c4-0x616b17 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6169e0 (push 0x616b18 followed by fs-segment stack chaining); handler 0x616b18 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006169c4(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint nNumber;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar7;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_1c;
  undefined1 local_18 [16];
  undefined4 local_8;
  
  puStack_2c = local_18 + 0x14;
  local_1c = 0;
  puStack_30 = &LAB_00616b18;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_8 = param_1;
  cVar1 = FUN_0043b948(*(undefined4 *)(*(int *)(param_4 + -4) + 8));
  if (cVar1 == '\0') {
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_4 + -4) + 8));
    uVar3 = FUN_00436ed0();
    FUN_006127c0(*(undefined4 *)(*(int *)(param_4 + -4) + 0x20),uVar3);
  }
  else {
    uVar3 = (**(code **)(**(int **)(*(int *)(param_4 + -4) + 8) + 0x24))();
    FUN_006126c4(*(undefined4 *)(*(int *)(param_4 + -4) + 0x20),uVar3);
  }
  uVar4 = FUN_006158e0(*(undefined4 *)(param_4 + -4),4);
  uVar4 = uVar4 & 0xffff;
  if (-1 < (int)(uVar4 - 1)) {
    nNumber = 0;
    do {
      if ((nNumber & 0x1f) == 0) {
        uVar5 = FUN_006158e0(*(undefined4 *)(param_4 + -4),4);
        iVar6 = MulDiv(nNumber,100,uVar5 & 0xffff);
        uVar3 = 0;
        FUN_0042742c(0,0,0,local_18,0);
        puVar7 = local_18;
        FUN_004077e0(&PTR_DAT_0060ebf8,&local_1c);
        FUN_004045b4(*(undefined4 *)(*(int *)(param_4 + -4) + 4),*(undefined4 *)(param_4 + -4),1,
                     local_1c,puVar7,uVar3,iVar6);
      }
      uVar3 = (**(code **)**(undefined4 **)(param_4 + -8))(*(undefined4 **)(param_4 + -8),nNumber);
      uVar2 = FUN_006158e0(*(undefined4 *)(param_4 + -4),3);
      FUN_00403188(uVar3,local_8,uVar2);
      uVar5 = FUN_006158e0(*(undefined4 *)(param_4 + -4),3);
      local_8 = local_8 + (uVar5 & 0xffff);
      nNumber = nNumber + 1;
      uVar4 = uVar4 - 1;
    } while (uVar4 != 0);
  }
  puVar7 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00616b1f;
  puStack_30 = (undefined1 *)0x616b17;
  FUN_004052dc(&local_1c,uStack_34,puVar7);
  return;
}

