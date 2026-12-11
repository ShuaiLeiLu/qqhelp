// rea decompile_all
// name: FUN_004f26d4
// address: 0x4f26d4
// body: available
// range: 0x4f26d4-0x4f281d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004f26d4(undefined4 *param_1,undefined4 param_2,int *param_3,int param_4)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  HDC hdcSrc;
  int cy;
  int cx;
  HDC hdc;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  byte bVar7;
  int x;
  int y;
  int x1;
  undefined4 uVar8;
  int y1;
  undefined4 uVar9;
  DWORD rop;
  int *local_8;
  
  bVar7 = 0;
  local_8 = param_3;
  if ((*(char *)(param_4 + -1) == '\0') &&
     (cVar1 = FUN_004f2de0(*(undefined4 *)(param_4 + -8)), cVar1 != '\x01')) {
    *(undefined4 *)(param_4 + -0x14) =
         *(undefined4 *)(*(int *)(*(int *)(param_4 + -8) + 0x6c) + 0x4c);
    puVar6 = param_1 + (uint)bVar7 * -2 + 1;
    puVar4 = (undefined4 *)(param_4 + -0x20 + (uint)bVar7 * -8);
    *param_1 = *(undefined4 *)(param_4 + -0x24);
    puVar5 = puVar4 + (uint)bVar7 * -2 + 1;
    *puVar6 = *puVar4;
    puVar6[(uint)bVar7 * -2 + 1] = *puVar5;
    (puVar6 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] = puVar5[(uint)bVar7 * -2 + 1];
    return;
  }
  uVar2 = FUN_00515d88(*(undefined4 *)(param_4 + -0x10),*(undefined4 *)(param_4 + -0xc));
  *(undefined4 *)(param_4 + -0x14) = uVar2;
  FUN_00407b64(0,0,*(undefined4 *)(param_4 + -0x10),param_1,*(undefined4 *)(param_4 + -0xc));
  uVar2 = FUN_0055aa68(param_4 + -0x24,1);
  uVar3 = FUN_0055aa54(param_4 + -0x24,1);
  local_8 = (int *)FUN_00515d88(uVar3,uVar2);
  rop = 0xcc0020;
  y1 = *(int *)(param_4 + -0x20);
  x1 = *(int *)(param_4 + -0x24);
  FUN_0043b8dc(*(undefined4 *)(*(int *)(*(int *)(param_4 + -8) + 0x6c) + 0x4c));
  hdcSrc = (HDC)FUN_00436ed0();
  cy = (**(code **)(*local_8 + 0x20))();
  cx = (**(code **)(*local_8 + 0x2c))();
  y = 0;
  x = 0;
  FUN_0043b8dc(local_8);
  hdc = (HDC)FUN_00436ed0();
  BitBlt(hdc,x,y,cx,cy,hdcSrc,x1,y1,rop);
  uVar2 = (**(code **)(**(int **)(param_4 + -0x14) + 0x20))();
  uVar9 = 6;
  uVar8 = 0;
  uVar3 = (**(code **)(**(int **)(param_4 + -0x14) + 0x2c))();
  FUN_00517834(local_8,*(undefined4 *)(param_4 + -0x14),uVar3,uVar8,uVar9,uVar2);
  cVar1 = FUN_004f2de0(*(undefined4 *)(param_4 + -8));
  if (cVar1 == '\x01') {
    uVar2 = FUN_004f2298(*(undefined4 *)(param_4 + -8));
    FUN_004f257c(*(undefined4 *)(param_4 + -0x14),uVar2);
  }
  FUN_00414340(&local_8);
  return;
}

