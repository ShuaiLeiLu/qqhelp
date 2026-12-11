// rea decompile_all
// name: FUN_00612b68
// address: 0x612b68
// body: available
// range: 0x612b68-0x612ccb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_00612b68(int *param_1)

{
  int iVar1;
  int *piVar2;
  byte bVar3;
  int extraout_EDX;
  int iVar4;
  undefined2 *puVar5;
  byte local_c24 [256];
  undefined2 local_b24 [384];
  int *local_824;
  byte *local_820;
  undefined2 *local_81c;
  int local_818;
  char local_812;
  undefined1 local_811;
  int local_804;
  int local_800 [511];
  
  if (param_1[2] < 2) {
    local_811 = 0;
  }
  else {
    *(undefined1 *)(param_1 + 4) = 1;
    local_811 = 1;
    (**(code **)(*param_1 + 0x10))(param_1,&local_804);
    FUN_00612aa8(0,param_1[2] + -1);
    iVar1 = param_1[2];
    iVar4 = extraout_EDX;
    if (-1 < iVar1 + -1) {
      iVar4 = 0;
      piVar2 = local_800;
      do {
        if (iVar4 != *piVar2) break;
        iVar4 = iVar4 + 1;
        piVar2 = piVar2 + 2;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    iVar1 = param_1[2];
    if (iVar4 != iVar1) {
      if (-1 < iVar1 + -1) {
        bVar3 = 0;
        piVar2 = local_800;
        do {
          local_c24[*piVar2] = bVar3;
          bVar3 = bVar3 + 1;
          piVar2 = piVar2 + 2;
          iVar1 = iVar1 + -1;
        } while (iVar1 != 0);
      }
      (**(code **)(*param_1 + 0x14))(param_1,local_c24);
      local_812 = '\0';
      local_818 = param_1[2];
      FUN_00403188(param_1[1],local_b24,local_818 * 3);
      iVar1 = param_1[2];
      if (-1 < iVar1 + -1) {
        iVar4 = 0;
        local_81c = local_b24;
        local_820 = local_c24;
        local_824 = &local_804;
        do {
          puVar5 = (undefined2 *)(param_1[1] + (uint)*local_820 * 3);
          *puVar5 = *local_81c;
          *(undefined1 *)(puVar5 + 1) = *(undefined1 *)(local_81c + 1);
          if ((*local_824 == 0) && (local_812 == '\0')) {
            local_812 = '\x01';
            local_818 = iVar4;
          }
          iVar4 = iVar4 + 1;
          local_824 = local_824 + 2;
          local_820 = local_820 + 1;
          local_81c = (undefined2 *)((int)local_81c + 3);
          iVar1 = iVar1 + -1;
        } while (iVar1 != 0);
      }
      param_1[2] = local_818;
      (**(code **)(*param_1 + 0x1c))();
    }
  }
  return local_811;
}

