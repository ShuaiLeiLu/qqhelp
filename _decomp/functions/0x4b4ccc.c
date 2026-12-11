// rea decompile_all
// name: FUN_004b4ccc
// address: 0x4b4ccc
// body: available
// range: 0x4b4ccc-0x4b4e42 inclusive
// range: 0x4b4e4a-0x4b4e6f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b4cec (push 0x4b4e70 followed by fs-segment stack chaining); handler 0x4b4e70 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4b4dc4 (push 0x4b4e43 followed by fs-segment stack chaining); handler 0x4b4e43 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b4ccc(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  byte bVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  int *piStack_74;
  undefined1 *puStack_70;
  int *piStack_6c;
  int *piStack_68;
  int *piStack_64;
  int *piStack_60;
  int *piStack_5c;
  int *piStack_58;
  int *piStack_54;
  int *piStack_50;
  int *piStack_4c;
  undefined1 *puStack_48;
  int *piStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_2c;
  int *local_28;
  undefined1 local_22 [2];
  int local_20;
  undefined1 local_1c [12];
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_34 = local_1c + 0x18;
  local_2c = 0;
  local_10 = 0;
  local_28 = (int *)0x0;
  puStack_38 = &LAB_004b4e70;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puVar1 = local_1c + 0x18;
  local_8 = param_1;
  if (*(char *)(param_1 + 0x18) == '\0') {
    uStack_40 = 0x4b4d0f;
    FUN_00407344(&local_28,*(undefined4 *)(param_1 + 0xc),&DAT_004b4e7c);
    puVar1 = puStack_34;
    if (local_28 != (int *)0x0) {
      uStack_40 = 0x4b4d21;
      uStack_40 = FUN_004059e8(&local_10);
      piStack_44 = local_28;
      puStack_48 = (undefined1 *)0x4b4d2b;
      (**(code **)(*local_28 + 0xc))();
      puStack_48 = local_1c;
      piStack_4c = local_28;
      piStack_50 = (int *)0x4b4d38;
      (**(code **)(*local_28 + 0x14))();
      bVar3 = DAT_004b4e8c;
      piStack_50 = &local_20;
      piStack_54 = local_28;
      piStack_58 = (int *)0x4b4d4b;
      (**(code **)(*local_28 + 0x1c))();
      if (local_20 != 0) {
        bVar3 = bVar3 | 1;
      }
      piStack_58 = &local_20;
      piStack_5c = local_28;
      piStack_60 = (int *)0x4b4d61;
      (**(code **)(*local_28 + 0x24))();
      if (local_20 != 0) {
        bVar3 = bVar3 | 2;
      }
      piStack_60 = &local_20;
      piStack_64 = local_28;
      piStack_68 = (int *)0x4b4d77;
      (**(code **)(*local_28 + 0x2c))();
      if (local_20 != 0) {
        bVar3 = bVar3 | 4;
      }
      piStack_68 = &local_20;
      piStack_6c = local_28;
      puStack_70 = (undefined1 *)0x4b4d8d;
      (**(code **)(*local_28 + 0x34))();
      if (local_20 != 0) {
        bVar3 = bVar3 | 8;
      }
      puStack_70 = local_22;
      piStack_74 = local_28;
      puStack_78 = (undefined1 *)0x4b4da3;
      (**(code **)(*local_28 + 0x44))();
      puStack_78 = (undefined1 *)0x4b4daf;
      local_c = (int *)FUN_00435b8c(PTR_PTR_004342e4,1);
      *(undefined1 *)(local_8 + 0x18) = 1;
      puStack_7c = &LAB_004b4e43;
      uStack_80 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_80;
      puStack_78 = local_1c + 0x18;
      (**(code **)(*local_c + 8))(local_c,*(undefined4 *)(local_8 + 0x1c));
      FUN_00405564(&local_2c,local_10);
      FUN_00435f88(local_c,local_2c);
      uVar2 = FUN_004034f4();
      FUN_00436000(local_c,uVar2);
      FUN_0043602c(local_c,bVar3);
      FUN_00436090(local_c,local_22[0]);
      (**(code **)(**(int **)(local_8 + 0x1c) + 8))(*(int **)(local_8 + 0x1c),local_c);
      puVar1 = puStack_78;
      *in_FS_OFFSET = uStack_80;
      puStack_78 = (undefined1 *)0x4b4e4a;
      *(undefined1 *)(local_8 + 0x18) = 0;
      puStack_7c = (undefined1 *)0x4b4e42;
      FUN_004043ac(local_c,uStack_80,puVar1);
      return;
    }
  }
  puStack_34 = puVar1;
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_004b4e77;
  puStack_38 = (undefined1 *)0x4b4e5f;
  FUN_004052dc(&local_2c,uStack_3c,puVar1);
  puStack_38 = (undefined1 *)0x4b4e67;
  FUN_00407300(&local_28);
  puStack_38 = (undefined1 *)0x4b4e6f;
  FUN_004059e8(&local_10);
  return;
}

