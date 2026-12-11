// rea decompile_all
// name: FUN_006bcf98
// address: 0x6bcf98
// body: available
// range: 0x6bcf98-0x6bd04b inclusive
// range: 0x6bd093-0x6bd22b inclusive
// range: 0x6bd236-0x6bd280 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bcfb6 (push 0x6bd281 followed by fs-segment stack chaining); handler 0x6bd281 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bcfc4 (push 0x6bd22c followed by fs-segment stack chaining); handler 0x6bd22c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6bd01c (push 0x6bd04c followed by fs-segment stack chaining); handler 0x6bd04c lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006bcf98(void)

{
  int *piVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  char cVar4;
  undefined1 uVar5;
  LPCSTR lpFileName;
  undefined4 extraout_ECX;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 4;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = &LAB_006bd281;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puStack_30 = &LAB_006bd22c;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  FUN_004055e8(&local_8,*(undefined4 *)(in_stack_00000004 + -4),&DAT_006bd298);
  cVar4 = FUN_0040d7ec(local_8);
  if (cVar4 == '\0') {
    FUN_0075f5fc(*(undefined4 *)PTR_DAT_00786710,&DAT_006bd2d0,0xff);
    FUN_005e5b04(&DAT_006bd2f4,(int)register0x00000010 + -0x1c);
    FUN_00407318(*(int *)(in_stack_00000004 + -0x10) + 4,unaff_EDI);
    FUN_006be7e8(*(undefined4 *)(in_stack_00000004 + -0x10));
  }
  else {
    FUN_0075f5fc(*(undefined4 *)PTR_DAT_00786710,&DAT_006bd2a8,0xff);
    puStack_40 = (undefined1 *)0x0;
    uStack_44 = 0x6bd011;
    FUN_0042bb4c(*(undefined4 *)(in_stack_00000004 + -8));
    puStack_40 = &LAB_006bd04c;
    uStack_44 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_44;
    FUN_004055e8(&local_c,*(undefined4 *)(in_stack_00000004 + -4),&DAT_006bd298,
                 *(undefined4 *)(in_stack_00000004 + -8));
    FUN_004a5940();
    uVar2 = uStack_44;
    *in_FS_OFFSET = local_c;
    uStack_44 = 0x6bd0a7;
    FUN_00405374(in_stack_00000004 + -0xc,*(undefined4 *)(*(int *)(in_stack_00000004 + -8) + 4),
                 uVar2);
    uStack_44 = 0x6bd0b5;
    FUN_00405b74((int)register0x00000010 + -0x18,*(undefined4 *)(in_stack_00000004 + -0xc));
    uStack_44 = 0x6bd0c0;
    FUN_005e5b04(unaff_ESI,(int)register0x00000010 + -0x14);
    uStack_44 = 0x6bd0d1;
    FUN_00407318(*(int *)(in_stack_00000004 + -0x10) + 4,unaff_EBX);
  }
  if (*(int *)(*(int *)(in_stack_00000004 + -0x10) + 4) == 0) {
    FUN_004055e8(&local_28,*(undefined4 *)(in_stack_00000004 + -4),&DAT_006bd298);
    lpFileName = (LPCSTR)FUN_0040579c(local_28);
    puStack_40 = (undefined1 *)0x6bd20e;
    DeleteFileA(lpFileName);
    puStack_40 = (undefined1 *)0x6bd217;
    FUN_006bcf98();
    *in_FS_OFFSET = 1;
  }
  else {
    piVar1 = *(int **)(*(int *)(in_stack_00000004 + -0x10) + 4);
    uVar5 = (**(code **)(*piVar1 + 0x2c))(piVar1,u_test_006bd300);
    *(undefined1 *)(in_stack_00000004 + -0x11) = uVar5;
    piVar1 = *(int **)(*(int *)(in_stack_00000004 + -0x10) + 4);
    (**(code **)(*piVar1 + 0x30))
              (piVar1,u_test_006bd300,
               CONCAT31((int3)((uint)extraout_ECX >> 8),*(undefined1 *)(in_stack_00000004 + -0x11))
               ^ 1);
    piVar1 = *(int **)(*(int *)(in_stack_00000004 + -0x10) + 4);
    cVar4 = (**(code **)(*piVar1 + 0x2c))(piVar1,u_test_006bd300);
    if (cVar4 == *(char *)(in_stack_00000004 + -0x11)) {
      puStack_40 = (undefined1 *)0x6bd17d;
      FUN_006bcf98();
      *in_FS_OFFSET = 1;
    }
    else {
      puStack_40 = (undefined1 *)0x0;
      uStack_44 = 0x6bd19a;
      FUN_0042bb4c(*(undefined4 *)(in_stack_00000004 + -8));
      piVar1 = *(int **)(*(int *)(in_stack_00000004 + -0x10) + 4);
      (**(code **)(*piVar1 + 0x8c))(piVar1,&local_24);
      FUN_00405564(&local_20,local_24);
      FUN_0042c5a0(*(undefined4 *)(in_stack_00000004 + -8),local_20);
      puStack_40 = *(undefined1 **)(in_stack_00000004 + -8);
      uStack_44 = 0x6bd1da;
      FUN_004a5a54();
      FUN_0042c228(*(undefined4 *)(in_stack_00000004 + -0x18),
                   *(undefined4 *)(in_stack_00000004 + -4));
      *in_FS_OFFSET = 1;
    }
  }
  puVar3 = local_24;
  *in_FS_OFFSET = puStack_2c;
  local_24 = &LAB_006bd288;
  local_28 = 0x6bd24b;
  FUN_004052dc(&local_28,puStack_2c,puVar3);
  local_28 = 0x6bd253;
  FUN_004059e8(&local_24);
  local_28 = 0x6bd25b;
  FUN_004052dc(&local_20);
  local_28 = 0x6bd263;
  FUN_00407300((int)register0x00000010 + -0x1c);
  local_28 = 0x6bd26b;
  FUN_004059e8((int)register0x00000010 + -0x18);
  local_28 = 0x6bd273;
  FUN_00407300((int)register0x00000010 + -0x14);
  local_28 = 0x6bd280;
  FUN_00405300(&local_10,3);
  return;
}

