// rea decompile_all
// name: FUN_006c1080
// address: 0x6c1080
// body: available
// range: 0x6c1080-0x6c118a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c1098 (push 0x6c118b followed by fs-segment stack chaining); handler 0x6c118b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c1080(int param_1)

{
  undefined1 *puVar1;
  ATOM AVar2;
  LPCSTR lpString;
  undefined4 uVar3;
  uint vk;
  uint uVar4;
  HWND hWnd;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  int id;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  puStack_20 = &LAB_006c118b;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  lpString = (LPCSTR)FUN_0040579c(*(undefined4 *)PTR_DAT_00786928);
  AVar2 = GlobalAddAtomA(lpString);
  *(uint *)PTR_DAT_007871fc = AVar2 - 0xc000;
  (**(code **)(**(int **)(param_1 + 4) + 0x4c))(*(int **)(param_1 + 4),u_HotKey_006c119c,&local_8);
  bVar5 = true;
  FUN_00405cb0(local_8);
  if (bVar5) {
    uVar3 = FUN_00495054(*(undefined4 *)(*(int *)PTR_DAT_00786648 + 0x2f8));
    FUN_00469c24(uVar3,PTR_DAT_00786620,PTR_DAT_007865dc);
  }
  else {
    (**(code **)(**(int **)(param_1 + 4) + 0x4c))
              (*(int **)(param_1 + 4),u_HotKey_006c119c,&local_10);
    FUN_00405564(&local_c,local_10);
    uVar3 = FUN_00469f10(local_c);
    FUN_00469c24(uVar3,PTR_DAT_00786620,PTR_DAT_007865dc);
  }
  vk = (uint)*(ushort *)PTR_DAT_00786620;
  uVar4 = FUN_006c1054(*PTR_DAT_007865dc);
  uVar4 = uVar4 & 0xffff;
  id = *(int *)PTR_DAT_007871fc;
  hWnd = (HWND)FUN_00460b1c(*(undefined4 *)PTR_DAT_00786710);
  RegisterHotKey(hWnd,id,uVar4,vk);
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_006c1192;
  puStack_20 = (undefined1 *)0x6c117a;
  FUN_004059e8(&local_10,uStack_24,puVar1);
  puStack_20 = (undefined1 *)0x6c1182;
  FUN_004052dc(&local_c);
  puStack_20 = (undefined1 *)0x6c118a;
  FUN_004059e8(&local_8);
  return;
}

