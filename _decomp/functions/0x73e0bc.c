// rea decompile_all
// name: FUN_0073e0bc
// address: 0x73e0bc
// body: available
// range: 0x73e0bc-0x73e288 inclusive
// range: 0x73e293-0x73e2c2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73e0e4 (push 0x73e2c3 followed by fs-segment stack chaining); handler 0x73e2c3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x73e0f2 (push 0x73e289 followed by fs-segment stack chaining); handler 0x73e289 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0073e0bc(int param_1,int *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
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
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_30 = (undefined1 *)0x73e0d9;
  local_c = param_2;
  local_8 = param_1;
  FUN_00407374(param_2);
  puStack_34 = &LAB_0073e2c3;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  uVar5 = 1;
  puStack_40 = &LAB_0073e289;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_c + 0x4c))(local_c,u_ecode_0073e2d8,&local_14);
  FUN_00405cb0(local_14,&DAT_0073e2e8);
  if ((bool)uVar5) {
    FUN_00406b60(local_8 + 0x2d4,PTR_DAT_006eba20);
    *(undefined4 *)(local_8 + 0x2dc) = 0;
    *(undefined4 *)(local_8 + 0x2e0) = 0;
    iVar2 = FUN_00406858(*(undefined4 *)PTR_DAT_007873e0);
    if (-1 < iVar2 + -1) {
      iVar4 = 0;
      do {
        FUN_0040d0a8(*(undefined4 *)(*(int *)PTR_DAT_007873e0 + iVar4 * 0x18),&local_20);
        FUN_004055e8(&local_1c,&LAB_0073e2f4,local_20);
        FUN_00405b74(&local_18,local_1c);
        uVar3 = (**(code **)(*local_c + 0x34))(local_c,local_18);
        *(undefined4 *)(*(int *)PTR_DAT_007873e0 + 8 + iVar4 * 0x18) = uVar3;
        uVar3 = FUN_0043db50(*(undefined4 *)(local_8 + 0x2dc),
                             *(undefined4 *)(*(int *)PTR_DAT_007873e0 + 8 + iVar4 * 0x18));
        *(undefined4 *)(local_8 + 0x2dc) = uVar3;
        if ((*(int *)(local_8 + 0x2c4) < **(int **)(*(int *)PTR_DAT_007873e0 + 0x14 + iVar4 * 0x18))
           || (*(int *)(local_8 + 0x2d8) < *(int *)(*(int *)PTR_DAT_007873e0 + 0x10 + iVar4 * 0x18))
           ) {
          uVar5 = 0;
        }
        else {
          uVar5 = 1;
        }
        *(undefined1 *)(*(int *)PTR_DAT_007873e0 + 0xc + iVar4 * 0x18) = uVar5;
        if (*(char *)(*(int *)PTR_DAT_007873e0 + 0xc + iVar4 * 0x18) != '\0') {
          *(int *)(local_8 + 0x2e0) = *(int *)(local_8 + 0x2e0) + 1;
          local_10 = FUN_00406858(*(undefined4 *)(local_8 + 0x2d4));
          FUN_00406a34(local_8 + 0x2d4,PTR_DAT_006eba20,1,local_10 + 1);
          *(int *)(*(int *)(local_8 + 0x2d4) + local_10 * 4) =
               *(int *)PTR_DAT_007873e0 + iVar4 * 0x18;
        }
        iVar4 = iVar4 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    FUN_0073dfac();
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_44;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_0073e2ca;
  puStack_34 = (undefined1 *)0x73e2ad;
  FUN_00405300(&local_20,2,puVar1);
  puStack_34 = (undefined1 *)0x73e2ba;
  FUN_00405a00(&local_18,2);
  puStack_34 = (undefined1 *)0x73e2c2;
  FUN_00407300(&local_c);
  return;
}

