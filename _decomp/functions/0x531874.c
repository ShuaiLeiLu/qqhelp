// rea decompile_all
// name: FUN_00531874
// address: 0x531874
// body: available
// range: 0x531874-0x5319ed inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x53189a (push 0x5319ee followed by fs-segment stack chaining); handler 0x5319ee lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00531874(int param_1,int *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined1 local_1c [8];
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)0x53188f;
  FUN_00405e38(&local_20,PTR_DAT_004d4a90);
  puStack_34 = &LAB_005319ee;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = local_1c + 0x18;
  if ((*(byte *)(param_1 + 0x1c) & 8) == 0) {
    puStack_30 = local_1c + 0x18;
    cVar2 = FUN_00460e20(*(undefined4 *)(param_1 + 0x264));
    if (((cVar2 != '\0') && (*(char *)(*(int *)(param_1 + 0x264) + 0x210) != '\0')) &&
       ((*(uint *)(param_1 + 0x244) & 0x20000) != 0x20000)) {
      *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) | 0x20000;
      cVar2 = FUN_0056e41c(*(undefined4 *)(param_1 + 0xc0),0);
      if (cVar2 == '\0') {
        if (*param_2 != 0) {
          FUN_00414340(param_2);
        }
        if (*(int *)PTR_DAT_0078772c != 0) {
          FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          (**(code **)PTR_DAT_0078772c)();
        }
      }
      else {
        if (*(int *)PTR_DAT_007871f0 != 0) {
          FUN_00460b1c(*(undefined4 *)(param_1 + 0x264));
          (**(code **)PTR_DAT_007871f0)();
        }
        if ((*param_2 != 0) && (*(char *)(*param_2 + 0x68) != '\0')) {
          FUN_00414340(param_2);
        }
        if (*param_2 == 0) {
          FUN_004052dc(local_1c);
          local_8 = 0xffffffff;
          local_10 = 0xffffffff;
          local_c = 0xffffffff;
          local_14 = 0xffffffff;
          uVar4 = *(undefined4 *)(param_1 + 0x264);
          uVar8 = *(undefined4 *)(param_1 + 0xc0);
          local_20 = uVar4;
          uVar3 = FUN_0056d940(*(undefined4 *)(param_1 + 0xc0));
          puVar7 = &local_20;
          uVar6 = 0;
          uVar4 = FUN_00460b1c(uVar4);
          iVar5 = FUN_004e5c98(PTR_PTR_004d53fc,1,uVar4,uVar6,puVar7,uVar3,uVar8);
          *param_2 = iVar5;
        }
      }
      *(uint *)(param_1 + 0x244) = *(uint *)(param_1 + 0x244) & 0xfffdffff;
    }
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_005319f5;
  puStack_34 = (undefined1 *)0x5319ed;
  FUN_00405f08(&local_20,PTR_DAT_004d4a90,puVar1);
  return;
}

