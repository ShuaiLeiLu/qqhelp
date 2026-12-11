// rea decompile_all
// name: FUN_005dde0c
// address: 0x5dde0c
// body: available
// range: 0x5dde0c-0x5de139 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5dde2b (push 0x5de13a followed by fs-segment stack chaining); handler 0x5de13a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005dde0c(int param_1,byte param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 uStack_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  uStack_8 = (uint)param_2 << 0x18;
  puStack_34 = &LAB_005de13a;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  FUN_005dddf0(param_1);
  if (*(char *)(param_1 + 6) == '\0') {
    if (uStack_8._3_1_ == '\x01') {
      *(undefined1 *)(param_1 + 6) = 2;
    }
    else {
      *(undefined1 *)(param_1 + 6) = 1;
    }
  }
  uVar3 = FUN_005de1f8(param_1);
  local_c = uVar3;
  iVar4 = (**(code **)PTR_DAT_00786638)();
  *(int *)(param_1 + 0x28) = iVar4;
  if (iVar4 == 0) {
    FUN_004077e0(PTR_PTR_007874f0,&local_10,uVar3);
    FUN_005d17b4(PTR_PTR_005db3d8,local_10);
  }
  cVar2 = FUN_005d1128();
  if (cVar2 != '\0') {
    if ((*(byte *)(param_1 + 5) & 1) == 0) {
      FUN_005d97f4(*(undefined4 *)(param_1 + 0x28),0x1000000);
    }
    else if (*(char *)(param_1 + 4) == '\x01') {
      FUN_005d9804(*(undefined4 *)(param_1 + 0x28),0x1000000);
    }
  }
  cVar2 = FUN_005d114c();
  if (cVar2 != '\0') {
    if ((*(byte *)(param_1 + 5) & 4) == 0) {
      FUN_005d97f4(*(undefined4 *)(param_1 + 0x28),0x2000000);
    }
    else if (*(char *)(param_1 + 4) == '\x01') {
      FUN_005d9804(*(undefined4 *)(param_1 + 0x28),0x2000000);
    }
  }
  cVar2 = FUN_005d1170();
  if (cVar2 != '\0') {
    if ((*(byte *)(param_1 + 5) & 8) == 0) {
      FUN_005d97f4(*(undefined4 *)(param_1 + 0x28),0x4000000);
    }
    else if (*(char *)(param_1 + 4) == '\x01') {
      FUN_005d9804(*(undefined4 *)(param_1 + 0x28),0x4000000);
    }
  }
  cVar2 = FUN_005d1194();
  if (cVar2 != '\0') {
    if ((*(byte *)(param_1 + 5) & 0x10) == 0) {
      FUN_005d97f4(*(undefined4 *)(param_1 + 0x28),0x10000000);
    }
    else if (*(char *)(param_1 + 4) == '\x01') {
      FUN_005d9804(*(undefined4 *)(param_1 + 0x28),0x10000000);
    }
  }
  cVar2 = FUN_005d11b8();
  if (cVar2 != '\0') {
    if ((*(byte *)(param_1 + 5) & 0x20) == 0) {
      FUN_005d97f4(*(undefined4 *)(param_1 + 0x28),0x8000000);
    }
    else if (*(char *)(param_1 + 4) == '\x01') {
      FUN_005d9804(*(undefined4 *)(param_1 + 0x28),0x8000000);
    }
  }
  FUN_005d9814(*(undefined4 *)(param_1 + 0x28),4);
  (**(code **)PTR_DAT_00786ce0)();
  (**(code **)PTR_DAT_00786b6c)();
  (**(code **)PTR_DAT_00786a54)();
  if ((*(int *)(param_1 + 8) != 0) || (*(int *)(param_1 + 0x20) != 0)) {
    cVar2 = FUN_005de508(param_1);
    if (cVar2 == '\0') {
      FUN_004077e0(PTR_PTR_00786618,&local_14);
      FUN_005d17b4(PTR_PTR_005db444,local_14);
    }
  }
  if (*(int *)(param_1 + 0xc) != 0) {
    cVar2 = FUN_005de520(param_1);
    if (cVar2 == '\0') {
      FUN_004077e0(PTR_PTR_00786a0c,&local_18);
      FUN_005d17b4(PTR_PTR_005db4b0,local_18);
    }
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    cVar2 = FUN_005de5fc(param_1);
    if (cVar2 == '\0') {
      FUN_004077e0(PTR_PTR_00787154,&local_1c);
      FUN_005d17b4(PTR_PTR_005db518,local_1c);
    }
  }
  if (*(int *)(param_1 + 0x14) != 0) {
    cVar2 = FUN_005de6d0(param_1);
    if (cVar2 == '\0') {
      FUN_004077e0(PTR_PTR_00787084,&local_20);
      FUN_005d17b4(PTR_PTR_005db580,local_20);
    }
  }
  if (*(char *)(param_1 + 0x2c) != '\0') {
    FUN_005d97ec(*(undefined4 *)(param_1 + 0x28),&DAT_005dbcc8);
  }
  if (*(int *)(param_1 + 0x24) == 0) {
    iVar4 = 1;
  }
  else {
    FUN_0040579c(*(undefined4 *)(param_1 + 0x24));
    iVar4 = (**(code **)PTR_DAT_0078739c)();
  }
  if (iVar4 < 1) {
    FUN_004077e0(PTR_PTR_00786aa4,&local_24);
    FUN_00594e4c(PTR_PTR_005db5ec,1,local_24);
    FUN_00404c50();
  }
  if (DAT_005de148 != *(char *)(param_1 + 0x1c)) {
    FUN_005de14c(param_1,*(undefined1 *)(param_1 + 0x1c),*(undefined1 *)(param_1 + 0x2d));
  }
  if (uStack_8._3_1_ == '\x01') {
    (**(code **)PTR_DAT_00786730)();
  }
  if (*(int *)(param_1 + 8) != 0) {
    FUN_005dc5bc(*(undefined4 *)(param_1 + 8));
    (**(code **)PTR_DAT_00786768)();
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_005de141;
  puStack_34 = (undefined1 *)0x5de139;
  FUN_00405300(&local_24,6,puVar1);
  return;
}

