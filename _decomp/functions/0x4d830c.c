// rea decompile_all
// name: FUN_004d830c
// address: 0x4d830c
// body: available
// range: 0x4d830c-0x4d8440 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004d830c(int *param_1,undefined4 param_2,undefined4 param_3,byte param_4,int param_5)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  HDC hdcSrc;
  int cy;
  int cx;
  HDC hdc;
  int x;
  undefined1 *puVar6;
  int y;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined1 *puVar9;
  int x1;
  int y1;
  DWORD rop;
  undefined1 local_58 [8];
  undefined1 local_50 [16];
  undefined1 local_40 [36];
  int local_1c;
  int local_18;
  int iStack_14;
  int iStack_10;
  int *local_c;
  undefined4 local_8;
  
  local_1c = *param_1;
  local_18 = param_1[1];
  iStack_14 = param_1[2];
  iStack_10 = param_1[3];
  local_8 = param_3;
  uVar2 = FUN_0055aa68(&local_1c,1);
  uVar3 = FUN_0055aa54(&local_1c,1);
  local_c = (int *)FUN_00515d88(uVar3,uVar2);
  puVar1 = (undefined4 *)(param_5 + 0x79c4 + (uint)param_4 * 0x18);
  FUN_0055af0c(local_8,local_1c,local_18,local_40);
  uVar2 = puVar1[4];
  uVar3 = puVar1[5];
  puVar9 = local_40;
  uVar8 = 1;
  uVar7 = param_2;
  uVar4 = (**(code **)(*local_c + 0x20))();
  puVar6 = local_50;
  uVar5 = (**(code **)(*local_c + 0x2c))();
  FUN_00407b64(0,0,uVar5,puVar6,uVar4);
  puVar6 = local_50;
  FUN_00407b80(0,0,local_58,puVar6,uVar7,uVar8,puVar9,uVar3,uVar2);
  FUN_0050ed10(*puVar1,puVar1[1],puVar1[3],param_5,local_c,local_58,puVar6,uVar7,uVar8,puVar9,uVar3,
               uVar2);
  uVar2 = (**(code **)(*local_c + 0x20))();
  puVar9 = local_50;
  uVar3 = (**(code **)(*local_c + 0x2c))();
  FUN_00407b64(0,0,uVar3,puVar9,uVar2);
  FUN_004d8014(local_c,puVar1[2],param_2,local_50,param_5);
  rop = 0xcc0020;
  y1 = 0;
  x1 = 0;
  FUN_0043b8dc(local_c);
  hdcSrc = (HDC)FUN_00436ed0();
  cy = (**(code **)(*local_c + 0x20))();
  cx = (**(code **)(*local_c + 0x2c))();
  x = local_1c;
  y = local_18;
  FUN_0043b8dc(local_8);
  hdc = (HDC)FUN_00436ed0();
  BitBlt(hdc,x,y,cx,cy,hdcSrc,x1,y1,rop);
  FUN_00414340(&local_c);
  return;
}

