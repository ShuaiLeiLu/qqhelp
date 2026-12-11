// rea decompile_all
// name: FUN_005213d4
// address: 0x5213d4
// body: available
// range: 0x5213d4-0x5215a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5213f5 (push 0x5215a4 followed by fs-segment stack chaining); handler 0x5215a4 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005213d4(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  HANDLE h;
  LONG LVar5;
  uint uVar6;
  HFONT pHVar7;
  LOGFONTA *lplf;
  int *piVar8;
  undefined4 *in_FS_OFFSET;
  LPVOID pv;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  lplf = (LOGFONTA *)(param_4 + -0x3c);
  piVar8 = (int *)(param_4 + -0x48);
  puStack_1c = &LAB_005215a4;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  iVar3 = FUN_0043b8dc(*(undefined4 *)(param_4 + -0x44));
  (**(code **)(**(int **)(iVar3 + 0xc) + 8))
            (*(int **)(iVar3 + 0xc),
             *(undefined4 *)(*(int *)(*(int *)(*piVar8 + 0x38) + 0x68) + 0x10));
  thunk_FUN_0046cbc8(*(undefined4 *)(param_4 + -0x4c));
  uVar4 = FUN_0051cb04();
  *(undefined4 *)(param_4 + -0x50) = uVar4;
  if (*(int *)(param_4 + -0x50) != 0) {
    uVar4 = FUN_00436088(*(undefined4 *)(*(int *)(param_4 + -0x50) + 0x68));
    iVar3 = FUN_0043b8dc(*(undefined4 *)(param_4 + -0x44));
    FUN_00436090(*(undefined4 *)(iVar3 + 0xc),uVar4);
  }
  *(LOGFONTA **)(param_4 + -0x40) = lplf;
  FUN_00435f70(*(undefined4 *)(*(int *)(*(int *)(*piVar8 + 0x38) + 0x68) + 0x10),&local_8);
  FUN_0040de54(param_4 + -0x20,local_8);
  pv = *(LPVOID *)(param_4 + -0x40);
  iVar3 = 0x3c;
  FUN_0043b8dc(*(undefined4 *)(param_4 + -0x44));
  h = (HANDLE)FUN_00436ed0();
  GetObjectA(h,iVar3,pv);
  *(undefined4 *)(param_4 + -0x34) = param_1;
  LVar5 = FUN_00435f40(*(undefined4 *)(*(int *)(*(int *)(*piVar8 + 0x38) + 0x68) + 0x10));
  lplf->lfHeight = LVar5;
  uVar6 = FUN_00436020(*(undefined4 *)(*(int *)(*(int *)(*piVar8 + 0x38) + 0x68) + 0x10));
  *(bool *)(param_4 + -0x26) = (uVar6 & 8) != 0;
  uVar6 = FUN_00436020(*(undefined4 *)(*(int *)(*(int *)(*piVar8 + 0x38) + 0x68) + 0x10));
  *(bool *)(param_4 + -0x28) = (uVar6 & 2) != 0;
  uVar6 = FUN_00436020(*(undefined4 *)(*(int *)(*(int *)(*piVar8 + 0x38) + 0x68) + 0x10));
  *(bool *)(param_4 + -0x27) = (uVar6 & 4) != 0;
  uVar6 = FUN_00436020(*(undefined4 *)(*(int *)(*(int *)(*piVar8 + 0x38) + 0x68) + 0x10));
  if ((uVar6 & 1) == 0) {
    *(undefined4 *)(param_4 + -0x2c) = 400;
  }
  else {
    *(undefined4 *)(param_4 + -0x2c) = 700;
  }
  uVar2 = FUN_00436088(*(undefined4 *)(*(int *)(*(int *)(*piVar8 + 0x38) + 0x68) + 0x10));
  *(undefined1 *)(param_4 + -0x25) = uVar2;
  *(undefined4 *)(param_4 + -0x38) = 0;
  *(undefined1 *)(param_4 + -0x24) = 0;
  *(undefined1 *)(param_4 + -0x23) = 0;
  *(undefined4 *)(param_4 + -0x30) = *(undefined4 *)(param_4 + -0x34);
  *(undefined1 *)(param_4 + -0x21) = 0;
  *(undefined1 *)(param_4 + -0x22) = 0;
  pHVar7 = CreateFontIndirectA(lplf);
  iVar3 = FUN_0043b8dc(*(undefined4 *)(param_4 + -0x44));
  FUN_00435f1c(*(undefined4 *)(iVar3 + 0xc),pHVar7);
  iVar3 = FUN_0043b8dc(*(undefined4 *)(param_4 + -0x44));
  FUN_00435d60(*(undefined4 *)(iVar3 + 0xc),
               *(undefined4 *)
                (*(int *)(*(int *)(*piVar8 + 0x38) + 0x7894) + 0x10 +
                *(int *)(param_4 + -0x54) * 300));
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_005215ab;
  puStack_1c = (undefined1 *)0x5215a3;
  FUN_004052dc(&local_8,uStack_20,puVar1);
  return;
}

