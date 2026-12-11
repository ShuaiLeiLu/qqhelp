// rea decompile_all
// name: FUN_0063ba98
// address: 0x63ba98
// body: available
// range: 0x63ba98-0x63bbd5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63baba (push 0x63bbd6 followed by fs-segment stack chaining); handler 0x63bbd6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0063ba98(undefined4 param_1,int *param_2,undefined4 param_3,undefined *param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int unaff_EBX;
  undefined *puVar4;
  undefined4 *in_FS_OFFSET;
  int local_2c;
  undefined *local_28;
  undefined4 local_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined1 local_c [2];
  undefined1 auStack_a [2];
  undefined4 local_8;
  
  puStack_1c = auStack_a + 6;
  iVar3 = 5;
  do {
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  puStack_20 = &LAB_0063bbd6;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = (undefined *)0x63bac4;
  local_8 = param_1;
  FUN_004052dc(param_2);
  local_28 = (undefined *)0x63bacc;
  cVar2 = FUN_00421e54(local_8);
  if (cVar2 == '\0') {
    local_28 = (undefined *)0x63bb96;
    FUN_00421a48(local_8,param_2);
  }
  else {
    local_28 = (undefined *)0x63bae1;
    iVar3 = FUN_00421df8(local_8,1);
    local_28 = (undefined *)0x63baeb;
    FUN_004052dc(local_c + -4);
    if (-1 < iVar3) {
      iVar3 = iVar3 + 1;
      puVar4 = (undefined *)0x0;
      do {
        local_2c = 1;
        local_28 = puVar4;
        FUN_00421ee0();
        local_28 = (undefined *)0x63bb13;
        cVar2 = FUN_00421e54(&local_24);
        if (cVar2 == '\0') {
          local_28 = (undefined *)0x63bb34;
          FUN_00421a48(&local_24,local_c);
        }
        else {
          local_28 = param_4;
          local_2c = 0x63bb26;
          FUN_0063ba98(&local_24,local_c);
        }
        local_28 = (undefined *)*param_2;
        local_2c = unaff_EBX;
        FUN_0040565c(param_2,3);
        if (puVar4 == (undefined *)0x0) {
          local_28 = (undefined *)0x63bb68;
          FUN_00403990(&local_2c,&local_28);
          local_28 = (undefined *)0x63bb77;
          FUN_00403960(&local_2c,&DAT_0063bbe4,2);
          local_28 = (undefined *)0x63bb82;
          FUN_00405540(local_c + -4,&local_2c);
        }
        puVar4 = puVar4 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  if (*param_2 != 0) {
    local_28 = &DAT_0063bbf0;
    local_2c = *param_2;
    FUN_0040565c(param_2,3);
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = local_24;
  puStack_1c = &LAB_0063bbdd;
  puStack_20 = (undefined1 *)0x63bbc8;
  FUN_0041b448(&local_24,local_24,puVar1);
  puStack_20 = (undefined1 *)0x63bbd5;
  FUN_00405300(local_c + -4,2);
  return;
}

