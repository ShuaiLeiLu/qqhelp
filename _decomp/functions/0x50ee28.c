// rea decompile_all
// name: FUN_0050ee28
// address: 0x50ee28
// body: available
// range: 0x50ee28-0x50ef5b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x50ee50 (push 0x50ef5c followed by fs-segment stack chaining); handler 0x50ef5c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050ee28(int *param_1,undefined4 param_2,undefined4 param_3,HDC param_4,undefined4 param_5,
                 int *param_6,undefined4 param_7,undefined4 param_8)

{
  char cVar1;
  undefined4 uVar2;
  int cy;
  int cx;
  HDC hdc;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  int x;
  int y;
  undefined1 *puVar6;
  int x1;
  int y1;
  DWORD rop;
  undefined4 uVar7;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined1 local_4c [8];
  undefined1 local_44 [16];
  int *local_34 [3];
  undefined4 local_28;
  undefined1 local_14;
  undefined4 local_10;
  undefined4 local_c;
  int *local_8;
  
  puStack_5c = (undefined1 *)0x50ee45;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_0040578c(param_2);
  puStack_60 = &LAB_0050ef5c;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  puStack_5c = (undefined1 *)(local_34 + 0xc);
  uVar2 = FUN_00566eac(param_7,local_c);
  cVar1 = FUN_005606e4(param_7,uVar2);
  if (cVar1 == '\0') {
    FUN_00405374(&local_c,local_10);
    uVar2 = FUN_00566eac(param_7,local_c);
  }
  cVar1 = FUN_005606e4(param_7,uVar2);
  if (cVar1 != '\0') {
    local_28 = param_5;
    bVar5 = param_4 != (HDC)0x0;
    if (bVar5) {
      rop = 0xcc0020;
      y1 = param_6[1];
      x1 = *param_6;
      cy = (**(code **)(*local_8 + 0x20))();
      cx = (**(code **)(*local_8 + 0x2c))();
      y = 0;
      x = 0;
      FUN_0043b8dc(local_8);
      hdc = (HDC)FUN_00436ed0();
      BitBlt(hdc,x,y,cx,cy,param_4,x1,y1,rop);
      local_34[0] = local_8;
    }
    else {
      local_34[0] = (int *)0x0;
    }
    uVar7 = 1;
    local_14 = bVar5;
    uVar3 = (**(code **)(*local_8 + 0x20))();
    puVar6 = local_44;
    uVar4 = (**(code **)(*local_8 + 0x2c))();
    FUN_00407b64(0,0,uVar4,puVar6,uVar3);
    puVar6 = local_44;
    FUN_00407b80(0,0,local_4c,puVar6,param_8,uVar7);
    FUN_0050e9fc(uVar2,local_c,local_34,0xffffffff,0xffffffff,param_7,local_8,local_4c,puVar6,
                 param_8,uVar7);
  }
  puVar6 = puStack_5c;
  *in_FS_OFFSET = uStack_64;
  puStack_5c = &LAB_0050ef63;
  puStack_60 = (undefined1 *)0x50ef5b;
  FUN_004052dc(&local_c,uStack_64,puVar6);
  return;
}

