// rea decompile_all
// name: FUN_005c6f00
// address: 0x5c6f00
// body: available
// range: 0x5c6f00-0x5c708c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c6f1d (push 0x5c708d followed by fs-segment stack chaining); handler 0x5c708d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c6f00(void)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 4;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = &LAB_005c708d;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = 0x5c6f2e;
  FUN_0040ca88(*(undefined4 *)(in_stack_00000004 + -4),&local_8);
  do {
    if (local_8 == 0) {
LAB_005c7072:
      puVar1 = local_1c;
      *in_FS_OFFSET = local_24;
      local_1c = &LAB_005c7094;
      local_20 = (undefined1 *)0x5c708c;
      FUN_00405300(&local_28,9,puVar1);
      return;
    }
    local_28 = 1;
    iVar3 = FUN_005bed58(&DAT_005c70a4,local_8,0xffffffff);
    if (iVar3 == 0) {
      (**(code **)(**(int **)(in_stack_00000004 + -8) + 0x38))
                (*(int **)(in_stack_00000004 + -8),local_8);
      goto LAB_005c7072;
    }
    cVar2 = *(char *)(local_8 + -1 + iVar3);
    FUN_004057fc(local_8,1,iVar3 + -1,(int)register0x00000010 + -0x14);
    FUN_0040cb5c(unaff_EBX,&local_c);
    FUN_004057fc(local_8,iVar3 + 1,0x7fffffff,&local_1c);
    FUN_0040cb28(local_1c,(int)register0x00000010 + -0x18);
    FUN_00405374(&local_8,unaff_ESI);
    FUN_004052dc(&local_10);
    if ((cVar2 != ';') && (local_8 != 0)) {
      cVar2 = FUN_0059a360(local_8,&DAT_005c70b0);
      if (cVar2 == '\0') {
        FUN_00597884(&local_8,&DAT_005c70bc,1,&local_24,1);
        FUN_0040ca88(local_24,&local_10);
      }
      else {
        FUN_0059a340(&local_8,1,1);
        FUN_00597884(&local_8,&DAT_005c70b0,1,&local_10,1);
        FUN_00597884(&local_8,&DAT_005c70bc,1,&local_20,1);
      }
      FUN_0040cb28(local_8,&local_28);
      FUN_00405374(&local_8,local_28);
    }
    if (local_c != 0) {
      FUN_0059a910(*(undefined4 *)(in_stack_00000004 + -8),local_c,local_10);
    }
  } while( true );
}

