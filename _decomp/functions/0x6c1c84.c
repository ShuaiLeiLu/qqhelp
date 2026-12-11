// rea decompile_all
// name: FUN_006c1c84
// address: 0x6c1c84
// body: available
// range: 0x6c1c84-0x6c1f06 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c1c9f (push 0x6c1f07 followed by fs-segment stack chaining); handler 0x6c1f07 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c1c84(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  int in_stack_00000004;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = (int *)0x0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_38 = &LAB_006c1f07;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  uVar2 = (**(code **)(**(int **)(in_stack_00000004 + -8) + 0x5c))
                    (*(int **)(in_stack_00000004 + -8),u_crops_006c1f1c);
  FUN_005ecadc(uVar2,*(undefined4 *)(in_stack_00000004 + -0xc),&local_10);
  (**(code **)(*local_10 + 0x4c))(local_10,u_cropGrow_006c1f2c,&local_c);
  FUN_00405564(&local_8,local_c);
  FUN_0042b0d4(*(undefined4 *)(in_stack_00000004 + -4),local_8);
  uVar2 = (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x14))();
  FUN_00406a34(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) +
                       *(int *)(in_stack_00000004 + -0x14) * 4) + 0x78,PTR_DAT_006c1204,1,uVar2);
  iVar3 = (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x14))();
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      (**(code **)(**(int **)(in_stack_00000004 + -4) + 0xc))
                (*(int **)(in_stack_00000004 + -4),iVar4,&local_14);
      uVar2 = FUN_0040d214(local_14);
      *(undefined4 *)
       (*(int *)(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) +
                         *(int *)(in_stack_00000004 + -0x14) * 4) + 0x78) + iVar4 * 4) = uVar2;
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  (**(code **)(**(int **)(in_stack_00000004 + -4) + 0xc))
            (*(int **)(in_stack_00000004 + -4),4,&local_18);
  uVar2 = FUN_0040d214(local_18);
  *(undefined4 *)
   (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) +
            *(int *)(in_stack_00000004 + -0x14) * 4) + 0x6c) = uVar2;
  iVar3 = *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) +
                  *(int *)(in_stack_00000004 + -0x14) * 4);
  if (*(int *)(iVar3 + 0x58) < 2) {
    *(undefined4 *)(iVar3 + 0x74) = *(undefined4 *)(iVar3 + 0x6c);
  }
  else {
    (**(code **)(**(int **)(in_stack_00000004 + -4) + 0xc))
              (*(int **)(in_stack_00000004 + -4),2,&local_1c);
    iVar4 = FUN_0040d214(local_1c);
    *(int *)(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) +
                     *(int *)(in_stack_00000004 + -0x14) * 4) + 0x70) =
         *(int *)(iVar3 + 0x6c) - iVar4;
    iVar3 = *(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) +
                    *(int *)(in_stack_00000004 + -0x14) * 4);
    *(int *)(iVar3 + 0x74) =
         (*(int *)(iVar3 + 0x58) + -1) * *(int *)(iVar3 + 0x70) + *(int *)(iVar3 + 0x6c);
  }
  (**(code **)(**(int **)(in_stack_00000004 + -4) + 0xc))
            (*(int **)(in_stack_00000004 + -4),3,&local_20);
  iVar3 = FUN_0040d214(local_20);
  if (*(int *)(*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) +
                       *(int *)(in_stack_00000004 + -0x14) * 4) + 0x6c) - iVar3 < 1) {
    *(undefined4 *)
     (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) +
              *(int *)(in_stack_00000004 + -0x14) * 4) + 0x130) = 4;
  }
  else {
    *(undefined4 *)
     (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) +
              *(int *)(in_stack_00000004 + -0x14) * 4) + 0x130) = 5;
  }
  uVar5 = 1;
  (**(code **)(**(int **)(in_stack_00000004 + -4) + 0xc))
            (*(int **)(in_stack_00000004 + -4),0,&local_24);
  FUN_004056e8(local_24,&DAT_006c1f48);
  puVar1 = puStack_34;
  if ((bool)uVar5) {
    *(undefined1 *)
     (*(int *)(*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) +
              *(int *)(in_stack_00000004 + -0x14) * 4) + 0x7c) = 1;
  }
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_006c1f0e;
  puStack_38 = (undefined1 *)0x6c1eee;
  FUN_00405300(&local_24,5,puVar1);
  puStack_38 = (undefined1 *)0x6c1ef6;
  FUN_00407300(&local_10);
  puStack_38 = (undefined1 *)0x6c1efe;
  FUN_004059e8(&local_c);
  puStack_38 = (undefined1 *)0x6c1f06;
  FUN_004052dc(&local_8);
  return;
}

