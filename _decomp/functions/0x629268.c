// rea decompile_all
// name: FUN_00629268
// address: 0x629268
// body: available
// range: 0x629268-0x629373 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x629283 (push 0x629374 followed by fs-segment stack chaining); handler 0x629374 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00629268(ushort *param_1,undefined4 *param_2)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *in_FS_OFFSET;
  byte bVar8;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  bVar8 = 0;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_24 = &LAB_00629374;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  uVar1 = *param_1;
  if (uVar1 < 2) {
    *param_2 = DAT_0078576c;
    param_2[1] = DAT_00785770;
    param_2[2] = DAT_00785774;
    param_2[3] = DAT_00785778;
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  }
  else if (uVar1 == 0x100) {
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041eae4(&local_8,param_1);
    iVar4 = FUN_00628e04(PTR_PTR_00628820,1,local_8);
    puVar7 = param_2 + (uint)bVar8 * -2 + 1;
    puVar5 = (undefined4 *)(iVar4 + 8 + (uint)bVar8 * -8);
    *param_2 = *(undefined4 *)(iVar4 + 4);
    puVar6 = puVar5 + (uint)bVar8 * -2 + 1;
    *puVar7 = *puVar5;
    puVar7[(uint)bVar8 * -2 + 1] = *puVar6;
    (puVar7 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] = puVar6[(uint)bVar8 * -2 + 1];
  }
  else if (uVar1 == 8) {
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041eae4(&local_c,param_1);
    iVar4 = FUN_00628e04(PTR_PTR_00628820,1,local_c);
    puVar7 = param_2 + (uint)bVar8 * -2 + 1;
    puVar5 = (undefined4 *)(iVar4 + 8 + (uint)bVar8 * -8);
    *param_2 = *(undefined4 *)(iVar4 + 4);
    puVar6 = puVar5 + (uint)bVar8 * -2 + 1;
    *puVar7 = *puVar5;
    puVar7[(uint)bVar8 * -2 + 1] = *puVar6;
    (puVar7 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] = puVar6[(uint)bVar8 * -2 + 1];
  }
  else {
    uVar2 = *param_1;
    if ((uVar2 == 5) || (uVar2 == 7)) {
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0041dad4(param_1,uVar1 - 2);
      FUN_006294b8(param_2);
    }
    else if (uVar2 == *(ushort *)(DAT_00785784 + 4)) {
      iVar4 = *(int *)(param_1 + 4);
      *param_2 = *(undefined4 *)(iVar4 + 4);
      param_2[1] = *(undefined4 *)(iVar4 + 8);
      param_2[2] = *(undefined4 *)(iVar4 + 0xc);
      param_2[3] = *(undefined4 *)(iVar4 + 0x10);
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    }
    else {
      FUN_004077e0(PTR_PTR_00786e9c,&local_10);
      FUN_004124e0(PTR_DAT_0040c27c,1,local_10);
      FUN_00404c50();
    }
  }
  puVar3 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0062937b;
  puStack_24 = (undefined1 *)0x629373;
  FUN_00405300(&local_10,3,puVar3);
  return;
}

