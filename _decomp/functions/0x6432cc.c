// rea decompile_all
// name: FUN_006432cc
// address: 0x6432cc
// body: available
// range: 0x6432cc-0x6435a6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6432e5 (push 0x6435a7 followed by fs-segment stack chaining); handler 0x6435a7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006432cc(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_18 = &LAB_006435a7;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar3 = FUN_0040559c(*param_1);
  bVar4 = iVar3 == 0;
  if ((((!bVar4) &&
       ((((FUN_004056e8(*param_1,&DAT_006435c0), !bVar4 || (*(char *)(param_4 + -5) != '\x05')) &&
         (*(char *)(param_4 + -6) == '\0')) &&
        ((iVar3 = FUN_0040ca18(s_DISTINCT_006435cc,*param_1), iVar3 != 0 ||
         (*(char *)(param_4 + -5) != '\x05')))))) &&
      (iVar3 = FUN_0040ca18(&DAT_006435e0,*param_1), iVar3 != 0)) &&
     ((((iVar3 = FUN_0040ca18(s_ASCENDING_006435ec,*param_1), iVar3 != 0 &&
        (iVar3 = FUN_0040ca18(&DAT_00643600,*param_1), iVar3 != 0)) &&
       ((iVar3 = FUN_0040ca18(s_DESCENDING_00643610,*param_1), iVar3 != 0 &&
        (((iVar3 = FUN_0040ca18(s_SELECT_00643624,*param_1), iVar3 != 0 &&
          (iVar3 = FUN_0040ca18(&PTR_DAT_00643634,*param_1), iVar3 != 0)) &&
         (iVar3 = FUN_0040ca18(&DAT_00643640,*param_1), iVar3 != 0)))))) &&
      (iVar3 = FUN_0040ca18(&DAT_0064364c,*param_1), iVar3 != 0)))) {
    iVar3 = FUN_0040ca18(&DAT_0064365c,*param_1);
    if (iVar3 == 0) {
      cVar2 = FUN_00643210(&DAT_00643668,param_1);
      if (cVar2 == '\0') {
        local_8 = **(undefined4 **)(param_4 + -4);
        FUN_00405374(&local_c,*param_1,param_4);
        cVar2 = FUN_00643210(&DAT_00643678,param_1);
        if ((cVar2 == '\0') || (cVar2 = FUN_00643210(&DAT_00643668,param_1,param_4), cVar2 == '\0'))
        {
          **(undefined4 **)(param_4 + -4) = local_8;
          FUN_00405330(param_1,local_c,param_4);
        }
      }
    }
    else {
      iVar3 = FUN_0040ca18(&DAT_00643684,*param_1);
      if (((((iVar3 != 0) && (iVar3 = FUN_0040ca18(s_WHERE_00643694,*param_1), iVar3 != 0)) &&
           ((iVar3 = FUN_0040ca18(s_GROUP_006436a4,*param_1), iVar3 != 0 ||
            (cVar2 = FUN_00643210(&DAT_006436b4,param_1), cVar2 == '\0')))) &&
          ((((iVar3 = FUN_0040ca18(s_HAVING_006436c0,*param_1), iVar3 != 0 &&
             (iVar3 = FUN_0040ca18(s_UNION_006436d0,*param_1), iVar3 != 0)) &&
            (iVar3 = FUN_0040ca18(&DAT_006436e0,*param_1), iVar3 != 0)) &&
           ((iVar3 = FUN_0040ca18(&DAT_006436f0,*param_1), iVar3 != 0 ||
            (cVar2 = FUN_00643210(s_UPDATE_006436fc,param_1), cVar2 == '\0')))))) &&
         ((iVar3 = FUN_0040ca18(s_ORDER_0064370c,*param_1), iVar3 != 0 ||
          (cVar2 = FUN_00643210(&DAT_006436b4,param_1), cVar2 == '\0')))) {
        FUN_0040ca18(&DAT_00643668,*param_1);
      }
    }
  }
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_006435ae;
  puStack_18 = (undefined1 *)0x6435a6;
  FUN_004052dc(&local_c,uStack_1c,puVar1);
  return;
}

