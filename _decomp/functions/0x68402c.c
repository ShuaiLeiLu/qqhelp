// rea decompile_all
// name: FUN_0068402c
// address: 0x68402c
// body: available
// range: 0x68402c-0x6842c5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x684049 (push 0x6842fc followed by fs-segment stack chaining); handler 0x6842fc lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x684057 (push 0x6842d7 followed by fs-segment stack chaining); handler 0x6842d7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x684079 (push 0x6842c6 followed by fs-segment stack chaining); handler 0x6842c6 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0068402c(int param_1)

{
  uint uVar1;
  undefined1 *puVar2;
  int iVar3;
  uint uVar4;
  int extraout_EDX;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_006842fc;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_40 = &LAB_006842d7;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_48 = (undefined1 *)0x68406e;
  local_8 = param_1;
  FUN_00496674(*(undefined4 *)(*(int *)(param_1 + 0x344) + 0x22c));
  puStack_4c = &LAB_006842c6;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = FUN_00406858(*(undefined4 *)(*(int *)PTR_DAT_0078692c + 0x648));
  if (-1 < iVar3 + -1) {
    iVar6 = 0;
    local_c = iVar3;
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      if ((*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x648) + 0x10 + iVar6 * 0x20) != 0) &&
         (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x648) + iVar6 * 0x20) != 0)) {
        iVar3 = FUN_004964f8(*(undefined4 *)(*(int *)(local_8 + 0x344) + 0x22c));
        FUN_00496048(iVar3,*(int *)(*(int *)PTR_DAT_0078692c + 0x648) + iVar6 * 0x20);
        (**(code **)(**(int **)(iVar3 + 8) + 0x38))
                  (*(int **)(iVar3 + 8),
                   *(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x648) + 8 + iVar6 * 0x20));
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)PTR_DAT_0078692c + 0x648) + 0x10 + iVar6 * 0x20),&local_10);
        (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),local_10);
        FUN_0040d0a8(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x648) + iVar6 * 0x20),
                     &local_14);
        (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),local_14);
        FUN_0040d0a8(*(undefined4 *)
                      (*(int *)(*(int *)PTR_DAT_0078692c + 0x648) + 0x14 + iVar6 * 0x20),&local_18);
        FUN_004055a4(&local_18,&DAT_00684314);
        (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),local_18);
        FUN_0040f848(s_0_0000_00684320,&local_1c);
        (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),local_1c);
        if (*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x648) + 0x1c + iVar6 * 0x20) < 1) {
LAB_0068427b:
          (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),0);
        }
        else {
          FUN_006cee98(PTR_DAT_006cc754);
          uVar4 = FUN_006cc9f0(PTR_DAT_006cc700);
          uVar1 = *(uint *)(*(int *)(*(int *)PTR_DAT_0078692c + 0x648) + 0x1c + iVar6 * 0x20);
          iVar5 = (int)uVar1 >> 0x1f;
          if (iVar5 == extraout_EDX) {
            if (uVar1 <= uVar4) goto LAB_0068427b;
          }
          else if (iVar5 <= extraout_EDX) goto LAB_0068427b;
          FUN_006cdb5c(PTR_DAT_006cc700);
          FUN_00410c68(s_YYYY_MM_DD_HH_MM_SS_00684330,&local_20);
          (**(code **)(**(int **)(iVar3 + 8) + 0x38))(*(int **)(iVar3 + 8),local_20);
        }
      }
      iVar6 = iVar6 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  FUN_006e60a0(PTR_DAT_006cc700,*(undefined4 *)(local_8 + 0x344),0);
  puVar2 = puStack_48;
  *in_FS_OFFSET = uStack_50;
  puStack_48 = &LAB_006842cd;
  puStack_4c = (undefined1 *)0x6842c5;
  FUN_00496850(*(undefined4 *)(*(int *)(local_8 + 0x344) + 0x22c),uStack_50,puVar2);
  return;
}

