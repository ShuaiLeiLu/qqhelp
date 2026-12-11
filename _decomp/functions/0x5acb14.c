// rea decompile_all
// name: FUN_005acb14
// address: 0x5acb14
// body: available
// range: 0x5acb14-0x5acbdc inclusive
// range: 0x5acc08-0x5acd50 inclusive
// range: 0x5acd7c-0x5acdd3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5acb37 (push 0x5acdd4 followed by fs-segment stack chaining); handler 0x5acdd4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5acbbb (push 0x5acbdd followed by fs-segment stack chaining); handler 0x5acbdd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5acd2f (push 0x5acd51 followed by fs-segment stack chaining); handler 0x5acd51 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005acb14(int param_1,int *param_2)

{
  undefined1 *puVar1;
  byte bVar2;
  byte bVar3;
  undefined4 uVar4;
  int iVar5;
  undefined1 *unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  int *in_FS_OFFSET;
  int iStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  int iStack_38;
  int *piStack_34;
  undefined1 *puStack_30;
  undefined1 *local_2c;
  undefined4 uStack_28;
  undefined1 *local_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined1 auStack_a [6];
  
  uStack_1c = auStack_a + 6;
  iVar5 = 5;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  puStack_20 = &LAB_005acdd4;
  local_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  uStack_28 = 0x5acb48;
  FUN_00406b60(auStack_a + -10,PTR_DAT_005952f4);
  uStack_28 = 0x5acb56;
  FUN_00406b60(auStack_a + -0xe,PTR_DAT_005952f4);
  uStack_28 = 3;
  local_2c = (undefined1 *)0x5acb6b;
  FUN_00406a34(auStack_a + -6,PTR_DAT_005952f4,1);
  if (*(char *)(param_1 + 0xa0) == '\0') {
    unaff_EBX[2] = 0;
  }
  else {
    unaff_EBX[2] = 2;
  }
  uStack_1c = (undefined1 *)CONCAT13(unaff_EBX[2],(undefined3)uStack_1c);
  *unaff_EBX = 5;
  unaff_EBX[1] = 1;
  uStack_28 = 0;
  local_2c = (undefined1 *)0x5acbb0;
  FUN_005aa1a0(param_2,unaff_EBX,0xffffffff);
  puStack_30 = &LAB_005acbdd;
  piStack_34 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&piStack_34;
  iStack_38 = 0;
  puStack_3c = (undefined1 *)0x5acbd3;
  local_2c = auStack_a + 6;
  (**(code **)(*param_2 + 0xb0))(param_2,auStack_a + -6,2);
  *in_FS_OFFSET = iStack_38;
  if ((unaff_EBX[1] != uStack_1c._3_1_) || (unaff_EBX[1] == -1)) {
    puStack_30 = (undefined1 *)0x5acc24;
    FUN_004077e0(PTR_PTR_0078663c,&local_24);
    puStack_30 = (undefined1 *)0x5acc33;
    FUN_00594e4c(PTR_PTR_005a7280,1,local_24);
    puStack_30 = (undefined1 *)0x5acc38;
    FUN_00404c50();
  }
  if (*(char *)(param_1 + 0xa0) == '\x01') {
    puStack_30 = auStack_a + -10;
    piStack_34 = (int *)0x5acc5e;
    FUN_005996b8(*(undefined4 *)(param_1 + 0x94),0,0);
    piStack_34 = (int *)(auStack_a + -0xe);
    iStack_38 = 0x5acc74;
    FUN_005996b8(*(undefined4 *)(param_1 + 0x8c),0,0);
    iStack_38 = 0x5acc7c;
    uVar4 = FUN_00406858(unaff_ESI);
    iStack_38 = 0x5acc86;
    bVar2 = FUN_00598624(uVar4,0xff);
    iStack_38 = 0x5acc90;
    uVar4 = FUN_00406858(unaff_EDI);
    iStack_38 = 0x5acc9a;
    bVar3 = FUN_00598624(uVar4,0xff);
    uStack_1c._0_3_ = CONCAT12(bVar3,(undefined2)uStack_1c);
    iStack_38 = bVar2 + 3 + (uint)bVar3;
    puStack_3c = (undefined1 *)0x5accbf;
    FUN_00406a34(auStack_a + -6,PTR_DAT_005952f4,1);
    *unaff_EBX = 1;
    unaff_EBX[1] = bVar2;
    iStack_38 = 2;
    if (bVar2 != 0) {
      iStack_38 = 2;
      puStack_40 = (undefined1 *)0x5accee;
      puStack_3c = (undefined1 *)(uint)bVar2;
      FUN_00597850(unaff_ESI,0,auStack_a + -6);
      iStack_38 = bVar2 + 2;
    }
    unaff_EBX[iStack_38] = uStack_1c._2_1_;
    iStack_38 = iStack_38 + 1;
    if (uStack_1c._2_1_ != 0) {
      puStack_3c = (undefined1 *)(uint)uStack_1c._2_1_;
      puStack_40 = (undefined1 *)0x5acd14;
      FUN_00597850(unaff_EDI,0,auStack_a + -6);
    }
    iStack_38 = 0;
    puStack_3c = (undefined1 *)0x5acd24;
    FUN_005aa1a0(param_2,unaff_EBX,0xffffffff);
    puStack_40 = &LAB_005acd51;
    iStack_44 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&iStack_44;
    puStack_3c = auStack_a + 6;
    (**(code **)(*param_2 + 0xb0))(param_2,auStack_a + -6,2,0);
    puVar1 = puStack_30;
    *in_FS_OFFSET = iStack_38;
    if (unaff_EBX[1] != '\0') {
      puStack_30 = (undefined1 *)0x5acd92;
      FUN_004077e0(PTR_PTR_00786734,&local_2c,puVar1);
      puStack_30 = (undefined1 *)0x5acda1;
      FUN_00594e4c(PTR_PTR_005a72e8,1,local_2c);
      puStack_30 = (undefined1 *)0x5acda6;
      FUN_00404c50();
    }
  }
  puVar1 = local_24;
  *in_FS_OFFSET = (int)local_2c;
  local_24 = &LAB_005acddb;
  uStack_28 = 0x5acdc0;
  FUN_00405300(&local_2c,4,puVar1);
  uStack_28 = 0x5acdd3;
  FUN_00405f54(auStack_a + -0xe,PTR_DAT_005952f4,3);
  return;
}

