// rea decompile_all
// name: FUN_005057a0
// address: 0x5057a0
// body: available
// range: 0x5057a0-0x505924 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005057a0(int param_1,HDC param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int cy;
  int cx;
  HDC hdc;
  HDC pHVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  DWORD DVar8;
  int local_44;
  int local_40;
  int *local_34;
  int local_30;
  int local_2c;
  undefined4 local_28;
  char local_14;
  
  if (((*(byte *)(param_1 + 0x1c) & 0x10) == 0) &&
     (iVar1 = FUN_0056d940(*(undefined4 *)(param_1 + 0x288)),
     *(char *)(*(int *)(*(int *)(iVar1 + 0x6c) + 0x18) + 6) != '\0')) {
    return;
  }
  FUN_0056cd04(*(undefined4 *)(param_1 + 0x288),&local_34);
  FUN_00505a80(param_1,&local_44);
  iVar7 = local_40;
  iVar1 = local_44;
  if (local_14 == '\0') {
    iVar1 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
    FUN_00436648(*(undefined4 *)(iVar1 + 0x14),0);
    iVar1 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
    FUN_0043652c(*(undefined4 *)(iVar1 + 0x14),local_28);
    uVar2 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
    FUN_00436904(uVar2,&local_44);
  }
  else {
    DVar8 = 0xcc0020;
    iVar5 = local_2c + *(int *)(param_1 + 0x44) + local_40;
    iVar6 = local_30 + *(int *)(param_1 + 0x40) + local_44;
    FUN_0043b8dc(local_34);
    pHVar4 = (HDC)FUN_00436ed0();
    uVar2 = (**(code **)(*local_34 + 0x20))();
    uVar3 = FUN_0055aa68(&local_44,0);
    cy = FUN_0043da8c(uVar3,uVar2);
    uVar2 = (**(code **)(*local_34 + 0x2c))();
    uVar3 = FUN_0055aa54(&local_44,0);
    cx = FUN_0043da8c(uVar3,uVar2);
    FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
    hdc = (HDC)FUN_00436ed0();
    BitBlt(hdc,iVar1,iVar7,cx,cy,pHVar4,iVar6,iVar5,DVar8);
  }
  iVar1 = (**(code **)(**(int **)(param_1 + 0x228) + 0x14))();
  if (0 < iVar1) {
    FUN_00505308(param_1);
  }
  DVar8 = 0xcc0020;
  iVar1 = local_44;
  iVar7 = local_40;
  FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x288) + 0x4c));
  pHVar4 = (HDC)FUN_00436ed0();
  iVar5 = FUN_0055aa68(&local_44,0);
  iVar5 = iVar5 + 2;
  iVar6 = FUN_0055aa54(&local_44,0);
  BitBlt(param_2,local_44,local_40,iVar6,iVar5,pHVar4,iVar1,iVar7,DVar8);
  return;
}

