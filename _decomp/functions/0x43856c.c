// rea decompile_all
// name: FUN_0043856c
// address: 0x43856c
// body: available
// range: 0x43856c-0x438685 inclusive
// range: 0x4386aa-0x4386b3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4385f8 (push 0x4386a3 followed by fs-segment stack chaining); handler 0x4386a3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x43861f (push 0x438686 followed by fs-segment stack chaining); handler 0x438686 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_0043856c(int *param_1,int *param_2)

{
  undefined1 *puVar1;
  bool bVar2;
  char cVar3;
  undefined1 uVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 uVar9;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  if (param_2 != (int *)0x0) {
    puStack_20 = (undefined1 *)0x438584;
    iVar5 = FUN_004042f0(param_1);
    puStack_20 = (undefined1 *)0x43858d;
    iVar6 = FUN_004042f0(param_2);
    if (iVar5 == iVar6) {
      bVar2 = true;
      goto LAB_00438597;
    }
  }
  bVar2 = false;
LAB_00438597:
  puStack_20 = (undefined1 *)0x4385a1;
  cVar3 = (**(code **)(*param_1 + 0x1c))();
  if (cVar3 == '\0') {
    puStack_20 = (undefined1 *)0x4385ac;
    cVar3 = (**(code **)(*param_2 + 0x1c))();
    if (cVar3 == '\0') {
      if (bVar2) {
        puStack_20 = (undefined1 *)0x4385ea;
        puVar7 = (undefined4 *)FUN_0040437c(PTR_PTR_00426a34,1);
        puStack_24 = &LAB_004386a3;
        uStack_28 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_28;
        puStack_2c = (undefined1 *)0x438605;
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
        (**(code **)(*param_1 + 0x44))(param_1,puVar7);
        puStack_2c = (undefined1 *)0x438611;
        puVar8 = (undefined4 *)FUN_0040437c(PTR_PTR_00426a34,1);
        puStack_30 = &LAB_00438686;
        uStack_34 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_34;
        puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
        (**(code **)(*param_2 + 0x44))(param_2,puVar8);
        iVar5 = (**(code **)*puVar7)();
        iVar6 = (**(code **)*puVar8)();
        if (extraout_EDX_00 == extraout_EDX && iVar6 == iVar5) {
          uVar9 = (**(code **)*puVar7)();
          FUN_0040c8e0(puVar7[1],puVar8[1],uVar9);
        }
        puVar1 = puStack_2c;
        *in_FS_OFFSET = uStack_34;
        puStack_2c = &LAB_0043868d;
        puStack_30 = (undefined1 *)0x438685;
        uVar4 = FUN_004043ac(puVar8,uStack_34,puVar1);
        return uVar4;
      }
      return 0;
    }
  }
  puStack_20 = (undefined1 *)0x4385b7;
  cVar3 = (**(code **)(*param_1 + 0x1c))();
  if (cVar3 != '\0') {
    puStack_20 = (undefined1 *)0x4385c2;
    cVar3 = (**(code **)(*param_2 + 0x1c))();
    if (cVar3 != '\0') {
      return 1;
    }
  }
  return 0;
}

