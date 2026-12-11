// rea decompile_all
// name: FUN_004230f8
// address: 0x4230f8
// body: available
// range: 0x4230f8-0x4233a0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x423111 (push 0x4233a1 followed by fs-segment stack chaining); handler 0x4233a1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004230f8(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 *puVar1;
  byte bVar2;
  short *psVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined4 uVar6;
  byte bVar7;
  uint uVar8;
  undefined4 *in_FS_OFFSET;
  bool bVar9;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_24 = &LAB_004233a1;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  bVar2 = *(byte *)(*(int *)(param_4 + 0xc) + 3 + param_1);
  bVar7 = bVar2 & 0x7f;
  uVar8 = (uint)bVar7;
  bVar9 = (bVar2 & 0x80) == 0;
  if (uVar8 == 10) {
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00421bd8(*(int *)(param_4 + -4) + param_1 * 0x10);
  }
  else if (uVar8 == 0x48) {
    puVar1 = (undefined4 *)(*(int *)(param_4 + -8) + *(int *)(param_4 + -0xc) * 8);
    if (bVar9) {
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004057fc(**(undefined4 **)(param_4 + -0x10),1,0x7fffffff,&local_c);
      FUN_00405b74(puVar1,local_c);
      puVar1[1] = 0;
      *(undefined2 *)(*(int *)(param_4 + -4) + param_1 * 0x10) = 8;
      uVar6 = FUN_00405b84(*puVar1);
      *(undefined4 *)(*(int *)(param_4 + -4) + 8 + param_1 * 0x10) = uVar6;
    }
    else {
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_004057fc(*(undefined4 *)**(undefined4 **)(param_4 + -0x10),1,0x7fffffff,&local_8);
      FUN_00405b74(puVar1,local_8);
      puVar1[1] = **(undefined4 **)(param_4 + -0x10);
      *(undefined2 *)(*(int *)(param_4 + -4) + param_1 * 0x10) = 0x4008;
      *(undefined4 **)(*(int *)(param_4 + -4) + 8 + param_1 * 0x10) = puVar1;
    }
    *(int *)(param_4 + -0xc) = *(int *)(param_4 + -0xc) + 1;
  }
  else if (bVar9) {
    if (uVar8 == 0xc) {
      psVar3 = *(short **)(param_4 + -0x10);
      if (*psVar3 == 0x100) {
        puVar1 = (undefined4 *)(*(int *)(param_4 + -8) + *(int *)(param_4 + -0xc) * 8);
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_004057fc(*(undefined4 *)(psVar3 + 4),1,0x7fffffff,&local_10);
        FUN_00405b74(puVar1,local_10);
        puVar1[1] = 0;
        *(undefined2 *)(*(int *)(param_4 + -4) + param_1 * 0x10) = 8;
        uVar6 = FUN_00405b84(*puVar1);
        *(undefined4 *)(*(int *)(param_4 + -4) + 8 + param_1 * 0x10) = uVar6;
        *(int *)(param_4 + -0xc) = *(int *)(param_4 + -0xc) + 1;
      }
      else {
        puVar1 = (undefined4 *)(*(int *)(param_4 + -4) + param_1 * 0x10);
        *puVar1 = *(undefined4 *)psVar3;
        puVar1[1] = *(undefined4 *)(psVar3 + 2);
        puVar1[2] = *(undefined4 *)(psVar3 + 4);
        puVar1[3] = *(undefined4 *)(psVar3 + 6);
        *(int *)(param_4 + -0x10) = *(int *)(param_4 + -0x10) + 0xc;
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      }
    }
    else {
      *(ushort *)(*(int *)(param_4 + -4) + param_1 * 0x10) = (ushort)bVar7;
      iVar4 = *(int *)(PTR_DAT_007871a8 + uVar8 * 0xc + 4);
      if ((iVar4 - 1U < 2) || (iVar4 == 4)) {
        *(undefined4 *)(*(int *)(param_4 + -4) + 8 + param_1 * 0x10) =
             **(undefined4 **)(param_4 + -0x10);
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      }
      else if (iVar4 == 8) {
        *(undefined4 *)(*(int *)(param_4 + -4) + 8 + param_1 * 0x10) =
             **(undefined4 **)(param_4 + -0x10);
        *(undefined4 *)(*(int *)(param_4 + -4) + 0xc + param_1 * 0x10) =
             *(undefined4 *)(*(int *)(param_4 + -0x10) + 4);
        *(int *)(param_4 + -0x10) = *(int *)(param_4 + -0x10) + 4;
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      }
      else {
        FUN_00422fbc(*(undefined4 *)(param_4 + -0x14));
      }
    }
  }
  else {
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    if ((uVar8 == 0xc) &&
       (puStack_20 = (undefined1 *)((int)register0x00000010 + -4),
       *(short *)**(undefined4 **)(param_4 + -0x10) == 0x100)) {
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00422ffc(*(undefined4 *)(param_4 + -0x14),**(undefined4 **)(param_4 + -0x10),
                   **(undefined4 **)(param_4 + -0x10),8);
    }
    *(ushort *)(*(int *)(param_4 + -4) + param_1 * 0x10) = bVar7 | 0x4000;
    *(undefined4 *)(*(int *)(param_4 + -4) + 8 + param_1 * 0x10) =
         **(undefined4 **)(param_4 + -0x10);
  }
  puVar5 = puStack_20;
  *(int *)(param_4 + -0x10) = *(int *)(param_4 + -0x10) + 4;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_004233a8;
  puStack_24 = (undefined1 *)0x4233a0;
  FUN_00405300(&local_10,3,puVar5);
  return;
}

