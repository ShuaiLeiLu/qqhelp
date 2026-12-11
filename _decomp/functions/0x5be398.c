// rea decompile_all
// name: FUN_005be398
// address: 0x5be398
// body: available
// range: 0x5be398-0x5be468 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5be3bc (push 0x5be469 followed by fs-segment stack chaining); handler 0x5be469 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005be398(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  undefined1 *puVar2;
  int iVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  piVar4 = (int *)(param_4 + -4);
  puStack_20 = &LAB_005be469;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = param_2;
  FUN_004052dc(param_2);
  FUN_0040583c(param_1,1,1);
  *piVar4 = 1;
  do {
    iVar3 = FUN_0040559c(*param_1);
    if (iVar3 < *piVar4) {
LAB_005be43f:
      FUN_00597884(param_1,&DAT_005be480,1,&local_c,1);
      puVar2 = puStack_1c;
      *in_FS_OFFSET = uStack_24;
      puStack_1c = &LAB_005be470;
      puStack_20 = (undefined1 *)0x5be468;
      FUN_004052dc(&local_c,uStack_24,puVar2);
      return;
    }
    cVar1 = *(char *)(*param_1 + -1 + *piVar4);
    if (cVar1 == '\\') {
      iVar3 = FUN_0040559c(*param_1);
      if (*piVar4 < iVar3) {
        FUN_0040583c(param_1,*piVar4,1);
      }
    }
    else if (cVar1 == '\"') {
      FUN_004057fc(*param_1,1,*piVar4 + -1,local_8);
      FUN_004057fc(*param_1,*piVar4 + 1,0x7fffffff,param_1);
      goto LAB_005be43f;
    }
    *piVar4 = *piVar4 + 1;
  } while( true );
}

