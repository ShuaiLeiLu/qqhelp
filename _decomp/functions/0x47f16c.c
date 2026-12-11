// rea decompile_all
// name: FUN_0047f16c
// address: 0x47f16c
// body: available
// range: 0x47f16c-0x47f3fe inclusive
// range: 0x47f409-0x47f425 inclusive
// range: 0x47f430-0x47f445 inclusive
// range: 0x47f44d-0x47f474 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47f18e (push 0x47f475 followed by fs-segment stack chaining); handler 0x47f475 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47f1cd (push 0x47f446 followed by fs-segment stack chaining); handler 0x47f446 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47f1db (push 0x47f426 followed by fs-segment stack chaining); handler 0x47f426 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x47f2d0 (push 0x47f3ff followed by fs-segment stack chaining); handler 0x47f3ff lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047f16c(int param_1,int *param_2)

{
  undefined *puVar1;
  undefined1 *puVar2;
  char cVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int unaff_ESI;
  undefined4 *in_FS_OFFSET;
  bool bVar7;
  char *pcStack_54;
  undefined1 *puStack_50;
  undefined *puStack_4c;
  char *pcStack_48;
  undefined1 *puStack_44;
  undefined *puStack_40;
  undefined4 local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined4 local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  iVar6 = 7;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_20 = &LAB_0047f475;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = (undefined1 *)0x47f199;
  local_8 = param_2;
  FUN_004052dc(param_2);
  bVar7 = param_1 == 0;
  if (!bVar7) {
    local_28 = (undefined1 *)0x47f1ad;
    FUN_004056e8(param_1,&DAT_0047f48c);
    if (!bVar7) {
      local_28 = (undefined1 *)0x47f1bf;
      local_1c = (undefined1 *)FUN_0047e52c(PTR_DAT_0047e3f0,1);
      local_2c = &LAB_0047f446;
      local_30 = *in_FS_OFFSET;
      *in_FS_OFFSET = &local_30;
      local_38 = &LAB_0047f426;
      local_3c = *in_FS_OFFSET;
      *in_FS_OFFSET = &local_3c;
      puStack_40 = (undefined *)0x47f1eb;
      local_34 = (undefined1 *)((int)register0x00000010 + -4);
      local_28 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0047e608(local_1c,0x80000000);
      puStack_40 = (undefined *)0x47f1f7;
      FUN_0047e670(local_1c,param_1,0);
      puStack_40 = (undefined *)0x47f204;
      FUN_0047eaf4(local_1c,0,&local_c);
      if (local_c != (undefined1 *)0x0) {
        puStack_40 = (undefined *)0x47f21a;
        FUN_004055e8(&local_20,&DAT_0047f498,local_c);
        puStack_40 = (undefined *)0x47f227;
        cVar3 = FUN_0047e670(local_1c,local_20,0);
        if (cVar3 != '\0') {
          puStack_40 = (undefined *)0x47f24a;
          FUN_0047eaf4(local_1c,0,(int)register0x00000010 + -0x10);
          puStack_40 = &DAT_0047f498;
          puStack_44 = local_c;
          pcStack_48 = s__shell_open_command_0047f4a4;
          puStack_4c = (undefined *)0x47f264;
          FUN_0040565c(&local_24,3);
          puStack_4c = (undefined *)0x47f271;
          cVar3 = FUN_0047e670(local_1c,local_24,0);
          if (cVar3 == '\0') {
            puStack_4c = &DAT_0047f498;
            puStack_50 = local_c;
            pcStack_54 = s__shell__0047f4c0;
            FUN_0040565c(&local_28,3);
            puStack_4c = (undefined *)0x47f2ae;
            cVar3 = FUN_0047e670(local_1c,local_28,0);
            if (cVar3 != '\0') {
              puStack_4c = (undefined *)0x47f2c2;
              piVar4 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
              puStack_50 = &LAB_0047f3ff;
              pcStack_54 = (char *)*in_FS_OFFSET;
              *in_FS_OFFSET = &pcStack_54;
              puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
              FUN_0047e9b4(local_1c,piVar4);
              iVar6 = (**(code **)(*piVar4 + 0x14))();
              if (iVar6 != 0) {
                FUN_004052dc((int)register0x00000010 + -0x14);
                iVar6 = iVar6 + -1;
                if (-1 < iVar6) {
                  do {
                    (**(code **)(*piVar4 + 0xc))(piVar4,iVar6,&local_30);
                    FUN_0040c860(local_30,&local_2c);
                    iVar5 = FUN_004058e0(&DAT_0047f4d0,local_2c);
                    if (iVar5 != 0) {
                      (**(code **)(*piVar4 + 0xc))(piVar4,iVar6,(int)register0x00000010 + -0x14);
                    }
                    iVar6 = iVar6 + -1;
                  } while (iVar6 != -1);
                }
                if (unaff_ESI != 0) {
                  FUN_0040565c(&local_34,5);
                  cVar3 = FUN_0047e670(local_1c,local_34,0);
                  if (cVar3 != '\0') {
                    FUN_0047eaf4(local_1c,0,local_8);
                  }
                }
                if ((unaff_ESI == 0) && (iVar6 = (**(code **)(*piVar4 + 0x14))(), -1 < iVar6 + -1))
                {
                  iVar5 = 0;
                  do {
                    if (*local_8 == 0) {
                      (**(code **)(*piVar4 + 0xc))
                                (piVar4,iVar5,&local_3c,s__shell__0047f4c0,local_c,&DAT_0047f498);
                      FUN_0040565c(&local_38,5);
                      cVar3 = FUN_0047e670(local_1c,local_38,0);
                      if (cVar3 != '\0') {
                        FUN_0047eaf4(local_1c,0,local_8);
                      }
                    }
                    iVar5 = iVar5 + 1;
                    iVar6 = iVar6 + -1;
                  } while (iVar6 != 0);
                }
              }
              puVar1 = puStack_4c;
              *in_FS_OFFSET = pcStack_54;
              puStack_4c = (undefined *)0x47f411;
              FUN_004043ac(piVar4,pcStack_54,puVar1);
            }
          }
          else {
            puStack_4c = (undefined *)0x47f282;
            FUN_0047eaf4(local_1c,0,local_8);
          }
          puStack_4c = (undefined *)0x47f41c;
          FUN_0047f884(local_8,(int)register0x00000010 + -0x14);
          puVar2 = local_34;
          *in_FS_OFFSET = pcStack_48;
          *in_FS_OFFSET = local_3c;
          local_34 = (undefined1 *)0x47f44d;
          local_38 = (undefined1 *)0x47f445;
          FUN_004043ac(local_1c,local_3c,puVar2);
          return;
        }
      }
      puVar2 = local_34;
      *in_FS_OFFSET = local_3c;
      local_34 = (undefined1 *)0x47f238;
      FUN_00404cfc(0,local_3c,puVar2);
    }
  }
  puVar2 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_0047f47c;
  local_20 = (undefined1 *)0x47f467;
  FUN_00405300(&local_3c,8,puVar2);
  local_20 = (undefined1 *)0x47f474;
  FUN_00405300((int)register0x00000010 + -0x14,3);
  return;
}

