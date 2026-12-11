// rea decompile_all
// name: FUN_005c723c
// address: 0x5c723c
// body: available
// range: 0x5c723c-0x5c7359 inclusive
// range: 0x5c7361-0x5c736c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c7266 (push 0x5c735a followed by fs-segment stack chaining); handler 0x5c735a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_005c723c(int param_1,int param_2,int param_3,char param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_14;
  undefined1 auStack_10 [12];
  
  puStack_24 = (undefined1 *)0x5c725b;
  FUN_005c755c(param_1,1);
  puStack_28 = &LAB_005c735a;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = auStack_10 + 0xc;
  if ((param_4 != '\0') &&
     (local_14 = *(int *)(*(int *)(param_1 + 0x1c) + 8), puStack_24 = auStack_10 + 0xc,
     -1 < local_14 + -1)) {
    iVar5 = 0;
    puStack_24 = auStack_10 + 0xc;
    do {
      piVar3 = (int *)FUN_005c5e68(*(undefined4 *)(param_1 + 0x1c),iVar5);
      cVar2 = FUN_0059a348(piVar3[7],*(undefined4 *)(param_2 + 0x1c));
      if (cVar2 != '\0') {
        cVar2 = FUN_0059a348(piVar3[3],*(undefined4 *)(param_2 + 0xc));
        if ((cVar2 != '\0') && ((char)piVar3[0xe] == *(char *)(param_2 + 0x38))) {
          cVar2 = FUN_0059a348(piVar3[8],*(undefined4 *)(param_2 + 0x20));
          if (cVar2 != '\0') {
            if (param_3 != 0) {
              cVar2 = FUN_005c5d14(*(undefined4 *)(param_3 + 8));
              if ((cVar2 == '\0') && ((char)piVar3[6] != '\0')) {
                uVar4 = FUN_00404cfc();
                return uVar4 & 0xffffff00;
              }
            }
            *(int *)(param_2 + 0x30) = piVar3[0xc];
            *(int *)(param_2 + 0x34) = piVar3[0xd];
            FUN_00428be0(*(undefined4 *)(param_1 + 0x1c),iVar5);
            (**(code **)(*piVar3 + 0x10))(piVar3,0);
            FUN_004043ac(piVar3);
            break;
          }
        }
      }
      iVar5 = iVar5 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  cVar2 = FUN_005c6c9c(param_2);
  if (cVar2 == '\0') {
    FUN_00428b94(*(undefined4 *)(param_1 + 0x1c),param_2);
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = (undefined1 *)0x5c7361;
  puStack_28 = (undefined1 *)0x5c7359;
  uVar4 = FUN_005c7580(param_1,1,puVar1);
  return uVar4;
}

