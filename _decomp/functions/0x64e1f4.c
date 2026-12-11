// rea decompile_all
// name: FUN_0064e1f4
// address: 0x64e1f4
// body: available
// range: 0x64e1f4-0x64e230 inclusive
// range: 0x64e291-0x64e55f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64e20e (push 0x64e560 followed by fs-segment stack chaining); handler 0x64e560 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064e1f4(void)

{
  BSTR lpWideCharStr;
  undefined1 *puVar1;
  int iVar2;
  UINT UVar3;
  undefined4 uVar4;
  undefined4 extraout_EDX;
  int *in_FS_OFFSET;
  float10 in_ST0;
  int in_stack_00000004;
  LPSTR lpMultiByteStr;
  undefined8 uVar5;
  undefined4 *puVar6;
  int iStack_30;
  int iStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 local_10;
  undefined4 local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_24 = auStack_7 + 3;
  local_18 = 0;
  local_1c = 0;
  puStack_28 = &LAB_0064e560;
  iStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_2c;
  switch(*(undefined1 *)(*(int *)(in_stack_00000004 + -8) + 0x40)) {
  default:
    iStack_30 = 0;
    local_14 = *(undefined4 *)
                (PTR_PTR_00787698 + (uint)*(byte *)(*(int *)(in_stack_00000004 + -8) + 0x40) * 4);
    local_10 = 0xb;
    puStack_24 = auStack_7 + 3;
    FUN_00636704(*(undefined4 *)(in_stack_00000004 + -8),&local_18);
    local_c = local_18;
    local_8 = 0xb;
    puVar6 = &local_14;
    FUN_004077e0(PTR_PTR_00786f68,&local_1c);
    FUN_006341e0(local_1c,puVar6,1);
    break;
  case 1:
  case 0x17:
  case 0x23:
    puStack_24 = auStack_7 + 3;
    iVar2 = (**(code **)(**(int **)(in_stack_00000004 + -8) + 0x88))();
    *(undefined1 *)(*(int *)(in_stack_00000004 + -0xc) + iVar2) = 0;
    iStack_30 = 0;
    uVar5 = 0x64e2bb;
    iVar2 = (**(code **)(**(int **)(in_stack_00000004 + -8) + 0x88))();
    lpMultiByteStr = *(LPSTR *)(in_stack_00000004 + -0xc);
    lpWideCharStr = *(BSTR *)(in_stack_00000004 + -0x18);
    UVar3 = SysStringLen(lpWideCharStr);
    WideCharToMultiByte(0,0,lpWideCharStr,UVar3 + 1,lpMultiByteStr,iVar2,(LPCSTR)uVar5,
                        (LPBOOL)((ulonglong)uVar5 >> 0x20));
    break;
  case 2:
    if (*(short *)(in_stack_00000004 + -0x20) == 0x11) {
      **(ushort **)(in_stack_00000004 + -0xc) = (ushort)*(byte *)(in_stack_00000004 + -0x18);
      puStack_24 = auStack_7 + 3;
    }
    else {
      **(undefined2 **)(in_stack_00000004 + -0xc) = *(undefined2 *)(in_stack_00000004 + -0x18);
      puStack_24 = auStack_7 + 3;
    }
    break;
  case 3:
  case 0xe:
    iStack_30 = 0x64e36c;
    puStack_24 = auStack_7 + 3;
    uVar4 = FUN_0041c184(in_stack_00000004 + -0x20);
    **(undefined4 **)(in_stack_00000004 + -0xc) = uVar4;
    break;
  case 4:
    if (*(short *)(in_stack_00000004 + -0x20) == 0x11) {
      **(ushort **)(in_stack_00000004 + -0xc) = (ushort)*(byte *)(in_stack_00000004 + -0x18);
      puStack_24 = auStack_7 + 3;
    }
    else {
      **(undefined2 **)(in_stack_00000004 + -0xc) = *(undefined2 *)(in_stack_00000004 + -0x18);
      puStack_24 = auStack_7 + 3;
    }
    break;
  case 5:
    **(undefined2 **)(in_stack_00000004 + -0xc) = *(undefined2 *)(in_stack_00000004 + -0x18);
    puStack_24 = auStack_7 + 3;
    break;
  case 6:
  case 7:
    if (*(short *)(in_stack_00000004 + -0x20) == 5) {
      puVar6 = *(undefined4 **)(in_stack_00000004 + -0xc);
      *puVar6 = *(undefined4 *)(in_stack_00000004 + -0x18);
      puVar6[1] = *(undefined4 *)(in_stack_00000004 + -0x14);
      puStack_24 = auStack_7 + 3;
    }
    else {
      iStack_30 = 0x64e3a7;
      puStack_24 = auStack_7 + 3;
      FUN_0041dad4(in_stack_00000004 + -0x20);
      **(double **)(in_stack_00000004 + -0xc) = (double)in_ST0;
    }
    break;
  case 8:
    if (*(short *)(in_stack_00000004 + -0x20) == 6) {
      iStack_30 = in_stack_00000004;
      puStack_24 = auStack_7 + 3;
      FUN_0064e1ac();
    }
    else {
      iStack_30 = in_stack_00000004;
      puStack_24 = auStack_7 + 3;
      FUN_0041e430(in_stack_00000004 + -0x20);
      FUN_0064e1ac();
    }
    break;
  case 9:
  case 10:
  case 0xb:
    if (*(char *)(in_stack_00000004 + 8) == '\0') {
      puVar6 = *(undefined4 **)(in_stack_00000004 + -0xc);
      *puVar6 = *(undefined4 *)(in_stack_00000004 + -0x18);
      puVar6[1] = *(undefined4 *)(in_stack_00000004 + -0x14);
      puStack_24 = auStack_7 + 3;
    }
    else {
      iStack_30 = *(int *)(in_stack_00000004 + -0xc);
      puStack_24 = auStack_7 + 3;
      (**(code **)(**(int **)(in_stack_00000004 + -4) + 0xa8))
                (*(int **)(in_stack_00000004 + -4),*(undefined4 *)(in_stack_00000004 + -8),
                 in_stack_00000004 + -0x18);
    }
    break;
  case 0xc:
  case 0xd:
    if (*(char *)(in_stack_00000004 + 8) == '\0') {
      iStack_30 = 0x64e499;
      puStack_24 = auStack_7 + 3;
      FUN_0041b874(*(undefined4 *)(in_stack_00000004 + -0xc),in_stack_00000004 + -0x20);
    }
    else {
      iStack_30 = *(int *)(in_stack_00000004 + -0xc);
      puStack_24 = auStack_7 + 3;
      (**(code **)(**(int **)(in_stack_00000004 + -4) + 0xa8))
                (*(int **)(in_stack_00000004 + -4),*(undefined4 *)(in_stack_00000004 + -8),
                 in_stack_00000004 + -0x20);
    }
    break;
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x20:
    iStack_30 = 0x64e4f0;
    puStack_24 = auStack_7 + 3;
    FUN_0041b874(*(undefined4 *)(in_stack_00000004 + -0xc),in_stack_00000004 + -0x20);
    break;
  case 0x18:
    iStack_30 = 0x64e2f4;
    puStack_24 = auStack_7 + 3;
    FUN_00405b38(*(undefined4 *)(in_stack_00000004 + -0xc),
                 *(undefined4 *)(in_stack_00000004 + -0x18));
    break;
  case 0x19:
    iStack_30 = 0x64e4d2;
    puStack_24 = auStack_7 + 3;
    uVar4 = FUN_0041cc48(in_stack_00000004 + -0x20);
    puVar6 = *(undefined4 **)(in_stack_00000004 + -0xc);
    *puVar6 = uVar4;
    puVar6[1] = extraout_EDX;
    break;
  case 0x21:
    iStack_30 = 0x64e4af;
    puStack_24 = auStack_7 + 3;
    FUN_0041f7d0(*(undefined4 *)(in_stack_00000004 + -0xc),in_stack_00000004 + -0x20);
    break;
  case 0x22:
    iStack_30 = 0x64e4c5;
    FUN_0041f89c(*(undefined4 *)(in_stack_00000004 + -0xc),in_stack_00000004 + -0x20);
  }
  puVar1 = puStack_28;
  *in_FS_OFFSET = iStack_30;
  puStack_28 = &LAB_0064e567;
  iStack_2c = 0x64e55f;
  FUN_00405300(&local_1c,2,puVar1);
  return;
}

