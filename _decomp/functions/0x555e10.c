// rea decompile_all
// name: FUN_00555e10
// address: 0x555e10
// body: available
// range: 0x555e10-0x555ee1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x555e2f (push 0x555ee2 followed by fs-segment stack chaining); handler 0x555ee2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

void FUN_00555e10(int param_1,int param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 *in_FS_OFFSET;
  byte bVar5;
  undefined1 *apuStackY_17f4 [1519];
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 **ppuStack_28;
  undefined4 local_18;
  undefined1 *local_8;
  
  bVar5 = 0;
  ppuStack_28 = apuStackY_17f4 + 0x5fc;
  local_8 = (undefined1 *)0x0;
  puStack_2c = &LAB_00555ee2;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &stack0xffffffd0;
  if (*(int *)(param_1 + 0x37c) == 0) {
    FUN_00407b64(0,0,0,param_3,0);
  }
  else {
    ppuStack_28 = apuStackY_17f4 + 0x5fc;
    iVar2 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
    if (iVar2 < 1) {
      FUN_0043e3a8(*(undefined4 *)(param_1 + 0x37c),param_2,&stack0xffffffe8);
    }
    else {
      uVar3 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
      FUN_00406a34(&stack0xfffffff8,PTR_LAB_00555dec,1,uVar3);
      uVar3 = FUN_00429bc8(*(undefined4 *)(param_1 + 0x23c));
      FUN_0043e3c8(*(undefined4 *)(param_1 + 0x37c),uVar3,local_8);
      FUN_0043e3a8(*(undefined4 *)(param_1 + 0x37c),*(undefined4 *)(local_8 + param_2 * 4),
                   &stack0xffffffe8);
    }
    puVar4 = param_3 + (uint)bVar5 * -2 + 1;
    *param_3 = local_18;
    *puVar4 = apuStackY_17f4[(uint)bVar5 * -2 + 0x5f8];
    puVar4[(uint)bVar5 * -2 + 1] = apuStackY_17f4[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9];
    (puVar4 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
         (apuStackY_17f4 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9)[(uint)bVar5 * -2 + 1];
  }
  puVar1 = (undefined1 *)ppuStack_28;
  *in_FS_OFFSET = uStack_30;
  ppuStack_28 = (undefined1 **)&LAB_00555ee9;
  puStack_2c = (undefined1 *)0x555ee1;
  FUN_00406b60(&stack0xfffffff8,PTR_LAB_00555dec,puVar1);
  return;
}

