// rea decompile_all
// name: FUN_00626884
// address: 0x626884
// body: available
// range: 0x626884-0x626acf inclusive
// range: 0x626aed-0x626af5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6268a2 (push 0x626ad0 followed by fs-segment stack chaining); handler 0x626ad0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00626884(int *param_1,int param_2,int param_3,undefined4 param_4,int param_5,
                 u_short param_6,int param_7)

{
  char cVar1;
  u_short uVar2;
  char *pcVar3;
  ulong uVar4;
  int iVar5;
  char *pcVar6;
  HWND pHVar7;
  HANDLE pvVar8;
  char cVar9;
  int *in_FS_OFFSET;
  u_int uVar10;
  undefined **proto;
  int *piVar11;
  int iStack_24;
  undefined1 *puStack_20;
  int iStack_1c;
  int local_c;
  undefined4 local_8;
  
  iStack_1c = (int)register0x00000010 + -4;
  puStack_20 = &LAB_00626ad0;
  iStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_24;
  cVar1 = *(char *)((int)param_1 + 0x29);
  cVar9 = (char)param_4;
  local_8 = param_1;
  if (cVar1 == '\0') {
    if (cVar9 == '\0') {
      *(undefined1 *)((int)param_1 + 0x29) = 1;
      param_1[7] = 0;
      iStack_1c = (int)register0x00000010 + -4;
    }
    else {
      if (param_2 != 0) {
        iStack_1c = (int)register0x00000010 + -4;
        if (param_1[0x11] == 0) {
          iStack_1c = (int)register0x00000010 + -4;
          iVar5 = FUN_0040c77c(0x400);
          local_8[0x11] = iVar5;
        }
        iVar5 = 0x400;
        pcVar3 = (char *)local_8[0x11];
        pcVar6 = (char *)FUN_0040579c(param_2);
        uVar10 = 0x403;
        pHVar7 = (HWND)FUN_00626df8(local_8);
        pvVar8 = WSAAsyncGetHostByName(pHVar7,uVar10,pcVar6,pcVar3,iVar5);
        local_8[0xb] = (int)pvVar8;
        FUN_00626598(pvVar8 == (HANDLE)0x0,s_WSAASyncGetHostByName_00626b00);
        FUN_00405330(local_8 + 0x13,param_7);
        *(u_short *)(local_8 + 0x14) = param_6;
        local_8[0x15] = param_5;
        *(char *)((int)local_8 + 0x52) = cVar9;
        *(undefined1 *)((int)local_8 + 0x29) = 1;
        *in_FS_OFFSET = iStack_24;
        return;
      }
      if (param_3 == 0) {
        local_c = 0x456;
        piVar11 = &local_c;
        FUN_004045b4(param_1,param_1,6);
        (**(code **)(*local_8 + 8))(local_8,local_8[1]);
        if (local_c != 0) {
          FUN_0041259c(PTR_DAT_00625e54,1,PTR_PTR_0078643c);
          FUN_00404c50();
        }
        *in_FS_OFFSET = (int)piVar11;
        return;
      }
      *(undefined1 *)((int)param_1 + 0x29) = 1;
      iStack_1c = (int)register0x00000010 + -4;
      pcVar3 = (char *)FUN_0040579c(param_3);
      uVar4 = inet_addr(pcVar3);
      local_8[7] = uVar4;
    }
  }
  else if (cVar1 == '\x01') {
    if (param_7 != 0) {
      iStack_1c = (int)register0x00000010 + -4;
      if (param_1[0x11] == 0) {
        iStack_1c = (int)register0x00000010 + -4;
        iVar5 = FUN_0040c77c(0x400);
        local_8[0x11] = iVar5;
      }
      iVar5 = 0x400;
      pcVar3 = (char *)local_8[0x11];
      proto = &PTR_u_Id_0070636c_8_00626b18;
      pcVar6 = (char *)FUN_0040579c(param_7);
      uVar10 = 0x403;
      pHVar7 = (HWND)FUN_00626df8(local_8);
      pvVar8 = WSAAsyncGetServByName(pHVar7,uVar10,pcVar6,(char *)proto,pcVar3,iVar5);
      local_8[0xb] = (int)pvVar8;
      FUN_00626598(pvVar8 == (HANDLE)0x0,s_WSAASyncGetServByName_00626b24);
      *(undefined1 *)((int)local_8 + 0x29) = 2;
      *in_FS_OFFSET = iStack_24;
      return;
    }
    *(undefined1 *)((int)param_1 + 0x29) = 2;
    iStack_1c = (int)register0x00000010 + -4;
    uVar2 = htons(param_6);
    *(u_short *)((int)local_8 + 0x1a) = uVar2;
  }
  else {
    iStack_1c = (int)register0x00000010 + -4;
    if (cVar1 == '\x02') {
      *(undefined1 *)((int)param_1 + 0x29) = 0;
      if (cVar9 == '\0') {
        iStack_1c = (int)register0x00000010 + -4;
        FUN_00626d0c(param_1,param_5);
      }
      else {
        iStack_1c = (int)register0x00000010 + -4;
        FUN_00626d8c(param_1);
      }
    }
  }
  if (*(char *)((int)local_8 + 0x29) != '\0') {
    FUN_00626884(local_8,param_2,param_3,param_4,param_5,param_6,param_7);
  }
  *in_FS_OFFSET = iStack_24;
  return;
}

