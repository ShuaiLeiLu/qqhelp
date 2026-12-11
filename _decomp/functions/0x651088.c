// rea decompile_all
// name: FUN_00651088
// address: 0x651088
// body: available
// range: 0x651088-0x65119e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x65109f (push 0x65119f followed by fs-segment stack chaining); handler 0x65119f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00651088(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  puStack_1c = &LAB_0065119f;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if ((((((*(short *)(param_1 + 0x1f2) != 0) || (*(short *)(param_1 + 0x1fa) != 0)) ||
        (*(short *)(param_1 + 0x202) != 0)) ||
       ((*(short *)(param_1 + 0x20a) != 0 || (*(short *)(param_1 + 0x212) != 0)))) ||
      ((*(short *)(param_1 + 0x21a) != 0 ||
       ((*(short *)(param_1 + 0x222) != 0 || (*(short *)(param_1 + 0x22a) != 0)))))) ||
     ((*(short *)(param_1 + 0x232) != 0 ||
      ((*(short *)(param_1 + 0x23a) != 0 ||
       (puVar1 = (undefined1 *)((int)register0x00000010 + -4), *(short *)(param_1 + 0x242) != 0)))))
     ) {
    cVar2 = FUN_00651b64(param_1);
    if (cVar2 == '\x05') {
      cVar2 = FUN_00651d44(param_1);
      if (cVar2 == '\0') {
        FUN_004077e0(PTR_PTR_00786a24,&local_8);
        FUN_00634134(local_8,0);
      }
    }
    iVar3 = param_1;
    if (param_1 != 0) {
      iVar3 = param_1 + 0x250;
    }
    FUN_00407344(&local_c,iVar3,&DAT_006511ac,param_1 + 0x19c);
    FUN_006511bc(param_1,&local_10);
    (**(code **)(*local_10 + 0x14))();
    FUN_004b3354();
    puVar1 = puStack_18;
  }
  puStack_18 = puVar1;
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_006511a6;
  puStack_1c = (undefined1 *)0x65118e;
  FUN_00407300(&local_10,uStack_20,puVar1);
  puStack_1c = (undefined1 *)0x651196;
  FUN_00407300(&local_c);
  puStack_1c = (undefined1 *)0x65119e;
  FUN_004052dc(&local_8);
  return;
}

