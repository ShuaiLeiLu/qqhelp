// rea decompile_all
// name: FUN_004d2bcc
// address: 0x4d2bcc
// body: available
// range: 0x4d2bcc-0x4d2c9b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d2bcc(int param_1,HDC param_2,int param_3,byte param_4,undefined4 param_5,
                 undefined4 param_6,undefined4 param_7,undefined4 param_8,undefined4 param_9,
                 int param_10)

{
  int iVar1;
  int iVar2;
  HDC hdc;
  HDC pHVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int x;
  int y;
  DWORD DVar7;
  undefined1 local_10 [8];
  int *local_8;
  
  uVar5 = (uint)param_4 * *(int *)(param_1 + 0x30);
  iVar6 = (int)uVar5 >> 1;
  if (iVar6 < 0) {
    iVar6 = iVar6 + (uint)((uVar5 & 1) != 0);
  }
  local_8 = (int *)FUN_00515d88(*(undefined4 *)(param_1 + 0x34),iVar6 + *(int *)(param_1 + 0x30));
  DVar7 = 0xcc0020;
  pHVar3 = param_2;
  iVar6 = param_3;
  iVar4 = param_10;
  iVar1 = (**(code **)(*local_8 + 0x20))();
  iVar2 = (**(code **)(*local_8 + 0x2c))();
  y = 0;
  x = 0;
  FUN_0043b8dc(local_8);
  hdc = (HDC)FUN_00436ed0();
  BitBlt(hdc,x,y,iVar2,iVar1,pHVar3,iVar6,iVar4,DVar7);
  FUN_004d2928(param_1,local_8,0,local_10,param_4,param_5,param_6,param_7,param_8,param_9,0);
  DVar7 = 0xcc0020;
  iVar2 = 0;
  iVar1 = 0;
  FUN_0043b8dc(local_8);
  pHVar3 = (HDC)FUN_00436ed0();
  iVar6 = (**(code **)(*local_8 + 0x20))();
  iVar4 = (**(code **)(*local_8 + 0x2c))();
  BitBlt(param_2,param_3,param_10,iVar4,iVar6,pHVar3,iVar1,iVar2,DVar7);
  FUN_00414340(&local_8);
  return;
}

