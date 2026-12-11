// rea decompile_all
// name: FUN_0064c748
// address: 0x64c748
// body: available
// range: 0x64c748-0x64c865 inclusive
// range: 0x64c888-0x64c928 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64c769 (push 0x64c929 followed by fs-segment stack chaining); handler 0x64c929 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64c80f (push 0x64c866 followed by fs-segment stack chaining); handler 0x64c866 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064c748(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined4 unaff_EBX;
  int *unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 *local_48;
  undefined4 local_44;
  int *local_40;
  undefined4 local_3c;
  int iStack_38;
  undefined4 uStack_34;
  int *piStack_30;
  undefined1 **ppuStack_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  ppuStack_2c = (undefined1 **)((int)register0x00000010 + -4);
  iVar4 = 8;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_24 = &LAB_0064c929;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  if (*(int *)(param_1 + 0x178) == 0) {
    piStack_30 = (int *)0x64c782;
    local_20 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0064c3d0();
    piStack_30 = (int *)0x64c789;
    ppuStack_2c = (undefined1 **)((int)register0x00000010 + -4);
    FUN_0064c554();
    ppuStack_2c = (undefined1 **)0x64c792;
    FUN_00651e98(param_1);
    ppuStack_2c = (undefined1 **)0x64c797;
    iVar2 = FUN_00647908();
    ppuStack_2c = (undefined1 **)0x64c7a1;
    uVar3 = FUN_00651b64(param_1);
    ppuStack_2c = (undefined1 **)(iVar2 + (&DAT_00785ac0)[uVar3 & 0x7f]);
    piStack_30 = *(int **)(&DAT_00785c88 + (uint)*(byte *)(param_1 + 0x1df) * 4);
    uStack_34 = *(undefined4 *)(&DAT_00785b3c + (uint)*(byte *)(param_1 + 0x1de) * 4);
    local_48 = local_20;
    local_44 = unaff_EDI;
    local_40 = unaff_ESI;
    local_3c = unaff_EBX;
    iStack_38 = iVar4;
    (**(code **)(**(int **)(param_1 + 0x178) + 0xa0))();
    FUN_00407410();
    while( true ) {
      (**(code **)(**(int **)(param_1 + 0x178) + 0xdc))();
      ppuStack_2c = (undefined1 **)0x64c8a3;
      FUN_00407410();
      if (local_48 != (undefined1 *)0x0) break;
      piStack_30 = (int *)&LAB_0064c866;
      uStack_34 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_34;
      iStack_38 = 0x64c81a;
      ppuStack_2c = (undefined1 **)((int)register0x00000010 + -4);
      iStack_38 = FUN_00407300(&local_40);
      local_3c = 0x64c823;
      local_3c = FUN_0041b448(&local_3c);
      local_40 = *(int **)(param_1 + 0x178);
      local_44 = 0x64c836;
      (**(code **)(*local_40 + 0xf4))();
      FUN_00407410();
      FUN_00407318(param_1 + 0x178,local_40);
      if (*(int *)(param_1 + 0x178) == 0) {
        FUN_004124b4();
      }
      *in_FS_OFFSET = 0x64c89e;
    }
  }
  else {
    ppuStack_2c = (undefined1 **)0x64c8b7;
    FUN_00651088(param_1);
  }
  ppuStack_2c = (undefined1 **)0x64c8bf;
  uVar3 = FUN_00651e98(param_1);
  if ((uVar3 & 1) != 0) {
    ppuStack_2c = &local_48;
    piStack_30 = *(int **)(param_1 + 0x178);
    uStack_34 = 0x64c8d9;
    (**(code **)(*piStack_30 + 0xdc))();
    ppuStack_2c = (undefined1 **)0x64c8de;
    FUN_00407410();
    if (((uint)local_48 & 4) != 0) {
      ppuStack_2c = (undefined1 **)0x64c8ee;
      FUN_0063f2a8(param_1,0xc);
    }
  }
  ppuStack_2c = (undefined1 **)0x64c8f8;
  FUN_0063f804(param_1,0);
  puVar1 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_0064c930;
  local_24 = (undefined1 *)0x64c90d;
  FUN_004052dc(&local_44,local_28,puVar1);
  local_24 = (undefined1 *)0x64c915;
  FUN_00407300(&local_40);
  local_24 = (undefined1 *)0x64c928;
  FUN_00405f54(&local_3c,PTR_DAT_00401170,3);
  return;
}

