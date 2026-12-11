// rea decompile_all
// name: FUN_00640eac
// address: 0x640eac
// body: available
// range: 0x640eac-0x640eef inclusive
// range: 0x640f18-0x640ffe inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00640eac(int param_1,undefined1 param_2,uint param_3)

{
  undefined4 *puVar1;
  bool bVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined1 local_d;
  uint local_c;
  
  cVar3 = FUN_00641000(param_1);
  if ((cVar3 == '\0') && (*(char *)(param_1 + 0x9d) != '\n')) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  local_d = param_2;
  local_c = param_3;
  switch(param_2) {
  case 0:
    if ((*(char *)(param_3 + 0x42) == '\0') || (*(char *)(param_3 + 0x42) == '\x03')) {
      FUN_0063f2d4(param_1,1);
    }
    FUN_00640cec();
    break;
  case 2:
  case 3:
    FUN_00640d8c();
    break;
  case 4:
    *(undefined1 *)(*(int *)(param_1 + 0x40) + 0x35) = 0;
    cVar3 = FUN_00641000(param_1);
    if (cVar3 != '\0') {
      *(undefined1 *)(param_1 + 0x9e) = 4;
    }
    break;
  case 6:
    cVar3 = FUN_00641000(param_1);
    if (cVar3 != '\0') {
      local_d = 0xe;
      local_c = (uint)(*(char *)(param_1 + 0x9d) != '\0');
      bVar2 = true;
      *(undefined1 *)(param_1 + 0x9e) = 4;
    }
    break;
  case 7:
    FUN_00640e58();
    break;
  case 8:
    *(undefined1 *)(*(int *)(param_1 + 0x38) + 0x20) = 0;
    break;
  case 9:
    *(undefined1 *)(*(int *)(param_1 + 0x40) + 0x35) = 0;
  }
  if (bVar2) {
    iVar5 = *(int *)(*(int *)(param_1 + 0x44) + 8);
    if (-1 < iVar5 + -1) {
      iVar6 = 0;
      do {
        uVar4 = FUN_00428d5c(*(undefined4 *)(param_1 + 0x44),iVar6);
        FUN_0063d824(uVar4,local_d,local_c);
        iVar6 = iVar6 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    puVar1 = *(undefined4 **)(param_1 + 0x6c);
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)(puVar1,local_d,local_c);
    }
  }
  return;
}

