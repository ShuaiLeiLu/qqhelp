// rea decompile_all
// name: FUN_004cacac
// address: 0x4cacac
// body: available
// range: 0x4cacac-0x4cadb5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004cacac(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined4 uVar9;
  undefined1 auStack_80 [48];
  char local_50;
  undefined1 auStack_48 [16];
  undefined1 local_38 [8];
  undefined1 auStack_30 [36];
  
  iVar3 = 0;
  FUN_0056ee18(*(undefined4 *)(param_1 + 0x30),1);
  cVar1 = FUN_0056b7b0(*(undefined4 *)(param_1 + 0x30));
  if (cVar1 != '\0') {
    iVar3 = *(int *)(*(int *)(param_1 + 0x34) + 0x30);
    if (iVar3 == 0) {
      local_50 = '\x03';
    }
    else {
      uVar2 = FUN_00460b1c(iVar3);
      FUN_0050c810(auStack_80,uVar2,0);
    }
    if (local_50 == '\x03') {
      *(undefined1 *)(*(int *)(param_1 + 0x30) + 0x28) = 1;
      return 0;
    }
    FUN_0056cbe8(*(undefined4 *)(param_1 + 0x30));
    iVar3 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x30) + 0x4c));
    (**(code **)(**(int **)(iVar3 + 0xc) + 8))
              (*(int **)(iVar3 + 0xc),*(undefined4 *)(*(int *)(param_1 + 0x34) + 0x68));
    uVar9 = 0;
    iVar3 = *(int *)(param_1 + 0x34);
    FUN_00407b64(0,0,*(undefined4 *)(iVar3 + 0x48),auStack_48,*(undefined4 *)(iVar3 + 0x4c));
    puVar8 = auStack_48;
    FUN_00407b80(*(undefined4 *)(*(int *)(param_1 + 0x34) + 0x40),
                 *(undefined4 *)(*(int *)(param_1 + 0x34) + 0x44),local_38,puVar8,uVar9);
    puVar7 = local_38;
    uVar2 = *(undefined4 *)(*(int *)(param_1 + 0x30) + 0x4c);
    uVar6 = 0;
    uVar5 = 0;
    uVar4 = 0;
    FUN_0050c930(auStack_80,auStack_30);
    FUN_0050ef70(*(undefined4 *)(param_1 + 0x30),auStack_30,0,uVar4,uVar5,uVar6,uVar2,puVar7,puVar8,
                 uVar9);
  }
  FUN_00407b80(0,0,local_38);
  FUN_0056df7c(*(undefined4 *)(param_1 + 0x30),*(undefined4 *)(param_1 + 0x34),local_38);
  *(undefined1 *)(*(int *)(param_1 + 0x30) + 0x80) = 0;
  return CONCAT31((int3)((uint)iVar3 >> 8),1);
}

