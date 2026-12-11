// rea decompile_all
// name: FUN_0069e72c
// address: 0x69e72c
// body: available
// range: 0x69e72c-0x69e908 inclusive
// range: 0x69e91a-0x69e9a2 inclusive
// range: 0x69e9ad-0x69e9e0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69e761 (push 0x69e9e1 followed by fs-segment stack chaining); handler 0x69e9e1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69e782 (push 0x69e9a3 followed by fs-segment stack chaining); handler 0x69e9a3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x69e7a3 (push 0x69e909 followed by fs-segment stack chaining); handler 0x69e909 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0069e72c(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 fVar7;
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
  int *local_18;
  char local_d;
  undefined4 local_c;
  undefined4 local_8;
  
  local_20 = 0;
  puStack_30 = (undefined1 *)0x69e748;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_2);
  puStack_30 = (undefined1 *)0x69e756;
  FUN_00405e38(&local_1c,PTR_DAT_005e580c);
  puStack_34 = &LAB_0069e9e1;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  iVar5 = 0;
  puStack_3c = (undefined1 *)0x69e777;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00406b60(local_8 + 0x7c,PTR_DAT_00699d14);
  puStack_40 = &LAB_0069e9a3;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_48 = (undefined1 *)0x69e790;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  cVar2 = FUN_005e5b6c(local_c,&local_1c);
  if (cVar2 != '\0') {
    do {
      puStack_4c = &LAB_0069e909;
      uStack_50 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_50;
      local_d = '\0';
      puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_00406a34(local_8 + 0x7c,PTR_DAT_00699d14,1,iVar5 + 1);
      FUN_00405564(&local_20,local_1c);
      uVar3 = FUN_0040d250(local_20,0);
      uVar3 = FUN_00698d4c(*(undefined4 *)PTR_DAT_007871f4,uVar3);
      *(undefined4 *)(*(int *)(local_8 + 0x7c) + iVar5 * 8) = uVar3;
      iVar4 = (**(code **)(*local_18 + 0x80))();
      if (iVar4 == 0) {
        *(undefined1 *)(*(int *)(local_8 + 0x7c) + 4 + iVar5 * 8) = 0;
      }
      else if (iVar4 == 1) {
        *(undefined1 *)(*(int *)(local_8 + 0x7c) + 4 + iVar5 * 8) = 3;
      }
      else if (iVar4 == 2) {
        *(undefined1 *)(*(int *)(local_8 + 0x7c) + 4 + iVar5 * 8) = 2;
      }
      else if (iVar4 == 3) {
        *(undefined1 *)(*(int *)(local_8 + 0x7c) + 4 + iVar5 * 8) = 1;
      }
      if (*(char *)(*(int *)(local_8 + 0x7c) + 4 + iVar5 * 8) == '\x01') {
        iVar4 = FUN_00406858(*(undefined4 *)(local_8 + 0x68));
        if (-1 < iVar4 + -1) {
          iVar6 = 0;
          do {
            if ((**(int **)(*(int *)(local_8 + 0x68) + 4 + iVar6 * 0x48) ==
                 **(int **)(*(int *)(local_8 + 0x7c) + iVar5 * 8)) &&
               (0 < *(int *)(*(int *)(local_8 + 0x68) + 0xc + iVar6 * 0x48))) {
              local_d = '\x01';
              if ((local_8 == DAT_0078d9f8) &&
                 (*(double *)(DAT_0078d9f8 + 0xd8) == (double)_DAT_0069e9f0)) {
                fVar7 = in_ST6;
                FUN_006dd1dc(PTR_DAT_006cc7a8);
                *(double *)(DAT_0078d9f8 + 0xd8) = (double)in_ST0;
                in_ST0 = in_ST1;
                in_ST1 = in_ST2;
                in_ST2 = in_ST3;
                in_ST3 = in_ST4;
                in_ST4 = in_ST5;
                in_ST5 = in_ST6;
                in_ST6 = fVar7;
              }
              break;
            }
            iVar6 = iVar6 + 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
        }
        if (local_d == '\0') {
          *(undefined1 *)(*(int *)(local_8 + 0x7c) + 4 + iVar5 * 8) = 3;
        }
      }
      puVar1 = puStack_48;
      if (*(char *)(*(int *)(*(int *)(local_8 + 0x7c) + iVar5 * 8) + 0x88) != '\0') {
        *(undefined1 *)(*(int *)(local_8 + 0x7c) + 4 + iVar5 * 8) = 3;
      }
      iVar5 = iVar5 + 1;
      *in_FS_OFFSET = uStack_50;
      puStack_48 = (undefined1 *)0x69e922;
      cVar2 = FUN_005e5c14(&local_1c,uStack_50,puVar1);
    } while (cVar2 != '\0');
    puStack_48 = (undefined1 *)0x69e932;
    FUN_005e5c8c(&local_1c);
  }
  if ((local_8 == DAT_0078d9f8) && ((double)_DAT_0069e9f0 < *(double *)(DAT_0078d9f8 + 0xd8))) {
    puStack_48 = (undefined1 *)0x69e95e;
    iVar4 = FUN_00406858(*(undefined4 *)(local_8 + 0x68));
    iVar5 = DAT_0078d9f8;
    if (-1 < iVar4 + -1) {
      iVar6 = 0;
      do {
        if (0 < *(int *)(*(int *)(local_8 + 0x68) + 0xc + iVar6 * 0x48)) {
          *in_FS_OFFSET = uStack_44;
          goto LAB_0069e9b5;
        }
        iVar6 = iVar6 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    *(undefined4 *)(DAT_0078d9f8 + 0xd8) = 0;
    *(undefined4 *)(iVar5 + 0xdc) = 0;
  }
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = (undefined1 *)0x69e9b5;
  FUN_00407300(&local_c,uStack_44,puVar1);
LAB_0069e9b5:
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_0069e9e8;
  puStack_34 = (undefined1 *)0x69e9ca;
  FUN_004052dc(&local_20,uStack_38,puVar1);
  puStack_34 = (undefined1 *)0x69e9d8;
  FUN_00405f08(&local_1c,PTR_DAT_005e580c);
  puStack_34 = (undefined1 *)0x69e9e0;
  FUN_00407300(&local_c);
  return;
}

