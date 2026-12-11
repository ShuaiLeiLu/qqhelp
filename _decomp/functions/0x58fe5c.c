// rea decompile_all
// name: FUN_0058fe5c
// address: 0x58fe5c
// body: available
// range: 0x58fe5c-0x58ff79 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x58fe80 (push 0x58ff7a followed by fs-segment stack chaining); handler 0x58ff7a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0058fe5c(int *param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar5;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 local_20;
  int local_1c;
  undefined1 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_28 = 0;
  local_10 = 0;
  puStack_3c = &LAB_0058ff7a;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  local_8 = param_2;
  iVar3 = FUN_0058f038(param_1);
  if ((iVar3 == 0) && (*(char *)((int)param_1 + 0x6d) != '\0')) {
    FUN_004077e0(&PTR_DAT_0058904c,&local_10);
    FUN_004124e0(PTR_DAT_00425cf8,1,local_10);
    FUN_00404c50();
  }
  FUN_0058efb0(param_1);
  if (-1 < *(int *)(param_1[0xe] + 8) + -1) {
    iVar3 = 0;
    local_c = *(int *)(param_1[0xe] + 8);
    do {
      if (iVar3 == 0) {
        piVar4 = (int *)FUN_0058ec08(param_1[0xe],0);
        cVar2 = (**(code **)(*piVar4 + 0x7c))();
        if (cVar2 == '\x06') {
          puVar5 = &local_14;
          FUN_0058d858(piVar4,&local_28);
          local_24 = local_28;
          local_20 = 0xb;
          local_1c = param_1[0x17];
          local_18 = 0;
          FUN_0040e878(s_writing_declaration_with_encodin_0058ff90,&local_24,1,puVar5);
          (**(code **)(*param_1 + 0x30))(param_1,param_1,0,local_14);
        }
      }
      piVar4 = (int *)FUN_0058ec08(param_1[0xe],iVar3);
      (**(code **)(*piVar4 + 0x78))(piVar4,local_8);
      iVar3 = iVar3 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  (**(code **)*local_8)();
  FUN_0058efb0(param_1);
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_0058ff81;
  puStack_3c = (undefined1 *)0x58ff6c;
  FUN_004052dc(&local_28,uStack_40,puVar1);
  puStack_3c = (undefined1 *)0x58ff79;
  FUN_00405300(&local_14,2);
  return;
}

