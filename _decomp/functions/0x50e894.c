// rea decompile_all
// name: FUN_0050e894
// address: 0x50e894
// body: available
// range: 0x50e894-0x50e9e9 inclusive
// range: 0x50e9f1-0x50e9f9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x50e941 (push 0x50e9ea followed by fs-segment stack chaining); handler 0x50e9ea lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050e894(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,HDC param_5,
                 undefined4 *param_6,int *param_7,undefined4 param_8,byte param_9)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  HDC hdcSrc;
  int cy;
  int cx;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar6;
  int x1;
  int y1;
  DWORD rop;
  undefined1 *puVar7;
  undefined1 local_38 [2];
  undefined1 auStack_36 [14];
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int *local_14;
  undefined4 local_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  puVar7 = auStack_36 + 0x32;
  local_10 = *param_6;
  uStack_c = param_6[1];
  local_28 = *param_7;
  local_24 = param_7[1];
  local_20 = param_7[2];
  local_1c = param_7[3];
  if (param_4 == 0) {
    param_4 = *(int *)PTR_DAT_00786e3c;
  }
  if (param_4 != 0) {
    local_8 = param_3;
    cVar1 = FUN_005606e4(param_4,param_1);
    if ((((cVar1 != '\0') && (-1 < local_28)) && (-1 < local_24)) &&
       ((0 < local_20 - local_28 && (0 < local_1c - local_24)))) {
      local_18 = SaveDC(param_5);
      uVar2 = FUN_0055aa68(&local_28,1);
      uVar3 = FUN_0055aa54(&local_28,1);
      local_14 = (int *)FUN_00515d88(uVar3,uVar2);
      uVar2 = *in_FS_OFFSET;
      *in_FS_OFFSET = local_38 + -0x18;
      uVar4 = (uint)param_9;
      uVar3 = (**(code **)(*local_14 + 0x20))();
      puVar6 = local_38;
      uVar5 = (**(code **)(*local_14 + 0x2c))();
      FUN_00407b64(0,0,uVar5,puVar6,uVar3);
      FUN_0050e9fc(param_1,param_2,local_8,0xffffffff,0xffffffff,param_4,local_14,&local_10,local_38
                   ,param_8,uVar4);
      rop = 0xcc0020;
      y1 = 0;
      x1 = 0;
      FUN_0043b8dc(local_14);
      hdcSrc = (HDC)FUN_00436ed0();
      cy = FUN_0055aa68(&local_28,1);
      cx = FUN_0055aa54(&local_28,1);
      BitBlt(param_5,local_28,local_24,cx,cy,hdcSrc,x1,y1,rop);
      *in_FS_OFFSET = uVar2;
      FUN_00414340(&local_14,uVar2,puVar7);
      RestoreDC(param_5,local_18);
      return;
    }
  }
  return;
}

