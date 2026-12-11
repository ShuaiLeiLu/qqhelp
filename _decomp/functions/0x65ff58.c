// rea decompile_all
// name: FUN_0065ff58
// address: 0x65ff58
// body: available
// range: 0x65ff58-0x66015a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x65ff79 (push 0x66015b followed by fs-segment stack chaining); handler 0x66015b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0065ff58(int param_1)

{
  int y1;
  int x1;
  HDC hdcSrc;
  int cy;
  HDC hdc;
  uint uVar1;
  undefined4 *in_FS_OFFSET;
  int iVar2;
  undefined1 *puVar3;
  DWORD rop;
  undefined4 uVar4;
  undefined4 uStack_b4;
  undefined1 *puStack_b0;
  undefined1 *puStack_ac;
  int local_9c;
  undefined1 local_98 [8];
  undefined1 local_90 [16];
  undefined1 local_80 [48];
  char local_50;
  undefined4 local_48;
  int local_44;
  int local_40;
  undefined4 local_3c;
  char local_28;
  int local_24;
  int local_20;
  undefined1 local_14 [12];
  undefined4 local_8;
  
  puStack_ac = local_14 + 0x10;
  local_9c = 0;
  puStack_b0 = &LAB_0066015b;
  uStack_b4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_b4;
  FUN_0056cbe8(*(undefined4 *)(param_1 + 0x218));
  FUN_0050c97c(local_80,*(undefined4 *)(param_1 + 0x30),0);
  if (local_50 == '\x03') {
    *(undefined1 *)(*(int *)(param_1 + 0x218) + 0x28) = 1;
  }
  else {
    FUN_0050c930(local_80,&local_48);
    FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x48),&local_24,*(undefined4 *)(param_1 + 0x4c));
    FUN_0065fa50(param_1,local_14);
    if (local_28 == '\0') {
      if (*(int *)(param_1 + 0x30) != 0) {
        FUN_00407b64(0,0,*(undefined4 *)(param_1 + 0x48),local_90,local_8);
        puVar3 = local_90;
        FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
        uVar4 = FUN_00436ed0();
        FUN_00510860(uVar4,puVar3,local_3c);
      }
    }
    else {
      rop = 0xcc0020;
      y1 = *(int *)(param_1 + 0x44) + local_40;
      x1 = *(int *)(param_1 + 0x40) + local_44;
      FUN_0043b8dc(local_48);
      hdcSrc = (HDC)FUN_00436ed0();
      cy = FUN_0055aa68(local_14,0);
      iVar2 = *(int *)(param_1 + 0x48);
      FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c));
      hdc = (HDC)FUN_00436ed0();
      BitBlt(hdc,local_24,local_20,iVar2,cy,hdcSrc,x1,y1,rop);
    }
    if (*(int *)(param_1 + 0x214) < 0) {
      local_20 = 0;
    }
    else {
      uVar1 = FUN_0055aa68(local_14,0);
      local_20 = (int)uVar1 >> 1;
      if (local_20 < 0) {
        local_20 = local_20 + (uint)((uVar1 & 1) != 0);
      }
    }
    iVar2 = local_20;
    uVar4 = 0;
    FUN_00407b64(0,local_20,*(undefined4 *)(param_1 + 0x48),local_90,*(undefined4 *)(param_1 + 0x4c)
                );
    puVar3 = local_90;
    FUN_00407b80(*(undefined4 *)(param_1 + 0x40),*(int *)(param_1 + 0x44) + iVar2,local_98,puVar3,
                 uVar4);
    FUN_0050ef70(*(undefined4 *)(param_1 + 0x218),&local_48,0,0,0,1,
                 *(undefined4 *)(*(int *)(param_1 + 0x218) + 0x4c),local_98,puVar3,uVar4);
    FUN_0045a1b0(param_1,&local_9c);
    if (local_9c != 0) {
      FUN_006608e0(param_1,local_14,&local_48);
    }
    FUN_00407b80(0,0,local_98);
    FUN_0056df7c(*(undefined4 *)(param_1 + 0x218),param_1,local_98);
    *(undefined1 *)(*(int *)(param_1 + 0x218) + 0x80) = 0;
  }
  puVar3 = puStack_ac;
  *in_FS_OFFSET = uStack_b4;
  puStack_ac = &LAB_00660162;
  puStack_b0 = (undefined1 *)0x66015a;
  FUN_004052dc(&local_9c,uStack_b4,puVar3);
  return;
}

