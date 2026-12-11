// rea decompile_all
// name: FUN_004b3e94
// address: 0x4b3e94
// body: available
// range: 0x4b3e94-0x4b3f79 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unable to track spacebase fully for stack */

void FUN_004b3e94(int *param_1,int param_2,int param_3,undefined4 param_4)

{
  code *pcVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  LCID LVar6;
  int iVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  int iVar10;
  undefined1 auStack_b0 [128];
  int local_24;
  undefined1 local_20 [28];
  
  iVar10 = 0;
  iVar7 = (param_3 + 1) * -4;
  puVar3 = auStack_b0 + iVar7 + 0x80;
  local_24 = param_2;
  do {
    puVar8 = puVar3;
    *(undefined4 *)(puVar8 + -4) = 0x4b3ec8;
    iVar4 = FUN_0040ddbc(local_24);
    *(undefined4 *)(puVar8 + -4) = 0;
    *(undefined4 *)(puVar8 + -8) = 0;
    *(int *)(puVar8 + -0xc) = iVar4;
    *(int *)(puVar8 + -0x10) = local_24;
    *(undefined4 *)(puVar8 + -0x14) = 0;
    *(undefined4 *)(puVar8 + -0x18) = 0;
    *(undefined4 *)(puVar8 + -0x1c) = 0x4b3edb;
    iVar5 = MultiByteToWideChar(*(UINT *)(puVar8 + -0x18),*(DWORD *)(puVar8 + -0x14),
                                *(LPCSTR *)(puVar8 + -0x10),*(int *)(puVar8 + -0xc),
                                *(LPWSTR *)(puVar8 + -8),*(int *)(puVar8 + -4));
    iVar5 = iVar5 + 1;
    iVar2 = -(iVar5 * 2 + 3U & 0xfffffffc);
    if (iVar10 == 0) {
      *(int *)(auStack_b0 + iVar7 + 0x80) = (int)puVar8 + iVar2;
    }
    else {
      *(int *)(auStack_b0 + (param_3 - iVar10) * 4 + iVar7 + 0x80) = (int)puVar8 + iVar2;
    }
    *(int *)(puVar8 + iVar2 + -4) = iVar5;
    *(int *)(puVar8 + iVar2 + -8) = (int)puVar8 + iVar2;
    *(int *)(puVar8 + iVar2 + -0xc) = iVar4;
    *(int *)(puVar8 + iVar2 + -0x10) = local_24;
    *(undefined4 *)(puVar8 + iVar2 + -0x14) = 0;
    *(undefined4 *)(puVar8 + iVar2 + -0x18) = 0;
    *(undefined4 *)(puVar8 + iVar2 + -0x1c) = 0x4b3f22;
    MultiByteToWideChar(*(UINT *)(puVar8 + iVar2 + -0x18),*(DWORD *)(puVar8 + iVar2 + -0x14),
                        *(LPCSTR *)(puVar8 + iVar2 + -0x10),*(int *)(puVar8 + iVar2 + -0xc),
                        *(LPWSTR *)(puVar8 + iVar2 + -8),*(int *)(puVar8 + iVar2 + -4));
    *(undefined2 *)(puVar8 + iVar5 * 2 + iVar2 + -2) = 0;
    local_24 = local_24 + iVar4 + 1;
    iVar10 = iVar10 + 1;
    puVar3 = puVar8 + iVar2;
  } while (iVar10 != param_3);
  *(undefined4 *)(puVar8 + iVar2 + -4) = param_4;
  *(undefined4 *)(puVar8 + iVar2 + -8) = 0x4b3f41;
  LVar6 = GetThreadLocale();
  *(LCID *)(puVar8 + iVar2 + -8) = LVar6;
  *(int *)(puVar8 + iVar2 + -0xc) = param_3;
  *(undefined1 **)(puVar8 + iVar2 + -0x10) = auStack_b0 + iVar7 + 0x80;
  *(undefined **)(puVar8 + iVar2 + -0x14) = PTR_DAT_007865e8;
  *(int **)(puVar8 + iVar2 + -0x18) = param_1;
  pcVar1 = *(code **)(*param_1 + 0x14);
  puVar9 = puVar8 + iVar2 + -0x1c;
  *(undefined4 *)(puVar8 + iVar2 + -0x1c) = 0x4b3f59;
  iVar7 = (*pcVar1)();
  if (iVar7 == -0x7ffdfffa) {
    *(undefined1 **)(puVar9 + -4) = local_20 + 0x1c;
    *(undefined4 *)(puVar9 + -8) = 0x4b3f66;
    FUN_004b3e60();
  }
  else {
    *(undefined4 *)(puVar9 + -4) = 0x4b3f6e;
    FUN_004b3354();
  }
  return;
}

