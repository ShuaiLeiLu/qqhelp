// rea decompile_all
// name: FUN_004ebdcc
// address: 0x4ebdcc
// body: available
// range: 0x4ebdcc-0x4ebecb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004ebdcc(int param_1)

{
  int *piVar1;
  int dx;
  undefined4 uVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  undefined1 local_58 [12];
  int local_4c;
  char local_38;
  tagRECT local_34;
  undefined1 local_24 [16];
  undefined1 local_14 [8];
  
  piVar1 = *(int **)(*(int *)(param_1 + 0x6c) + 0x44);
  FUN_0056cbe8();
  FUN_0056cd04(*(undefined4 *)(param_1 + 0x6c),local_58);
  if ((local_38 == '\0') && (local_4c == 0xff00ff)) {
    *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x28) = 1;
    uVar2 = 0;
  }
  else {
    uVar2 = 1;
    uVar4 = 0;
    FUN_00407b64(0,0,piVar1[0x12],local_24,piVar1[0x13]);
    puVar3 = local_24;
    FUN_00407b80(piVar1[0x10],piVar1[0x11],local_14,puVar3,uVar4);
    FUN_0050ef70(*(undefined4 *)(param_1 + 0x6c),local_58,0,0,0,0,
                 *(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c),local_14,puVar3,uVar4);
    (**(code **)(*piVar1 + 0x44))(piVar1,&local_34);
    dx = -((uint)(*(char *)((int)piVar1 + 0x211) != '\0') * piVar1[0x85] + piVar1[0x86] +
          (uint)(*(char *)((int)piVar1 + 0x212) != '\0') * piVar1[0x85]);
    InflateRect(&local_34,dx,dx);
    uVar4 = FUN_0043b8dc(*(undefined4 *)(*(int *)(param_1 + 0x6c) + 0x4c));
    FUN_004ec00c(param_1,&local_34,uVar4);
    *(undefined1 *)(*(int *)(param_1 + 0x6c) + 0x80) = 0;
  }
  return uVar2;
}

