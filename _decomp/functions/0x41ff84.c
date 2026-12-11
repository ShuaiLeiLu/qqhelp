// rea decompile_all
// name: FUN_0041ff84
// address: 0x41ff84
// body: available
// range: 0x41ff84-0x420043 inclusive
// range: 0x42004b-0x4200be inclusive
// range: 0x4200c6-0x42015e inclusive
// range: 0x420166-0x4201f9 inclusive
// range: 0x420201-0x4202a8 inclusive
// range: 0x4202b0-0x4202cd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x420000 (push 0x420044 followed by fs-segment stack chaining); handler 0x420044 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x420076 (push 0x4200bf followed by fs-segment stack chaining); handler 0x4200bf lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x420116 (push 0x42015f followed by fs-segment stack chaining); handler 0x42015f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4201b2 (push 0x4201fa followed by fs-segment stack chaining); handler 0x4201fa lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x420265 (push 0x4202a9 followed by fs-segment stack chaining); handler 0x4202a9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041ff84(ushort *param_1,ushort *param_2,undefined4 param_3)

{
  ushort uVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_44;
  undefined1 *puStackY_40;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  _union_2683 local_2c;
  int *local_1c;
  int *local_18;
  ushort local_14;
  ushort local_12;
  undefined4 local_10;
  ushort *local_c;
  undefined4 local_8;
  
  puVar4 = (undefined1 *)((int)register0x00000010 + -4);
  puVar5 = (undefined1 *)((int)register0x00000010 + -4);
  puVar6 = (undefined1 *)((int)register0x00000010 + -4);
  puVar3 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  if ((*param_1 & 0xfff) < 0x10f) {
    cVar2 = FUN_0042368c(*param_2,&local_1c);
    if (cVar2 == '\0') {
      FUN_0041ac98();
    }
    else {
      cVar2 = (**(code **)(*local_1c + 4))(local_1c,local_8,local_10);
      if (cVar2 == '\0') {
        VariantInit((VARIANTARG *)&local_2c.n2);
        puStackY_40 = (undefined1 *)*in_FS_OFFSET;
        *in_FS_OFFSET = &puStackY_40;
        uStackY_44 = 0x42008a;
        FUN_0041bdc0(&local_2c,local_c,*local_8);
        if (*local_8 != local_2c.n2.vt) {
          uStackY_44 = 0x42009b;
          FUN_0041aba8();
        }
        uStackY_44 = 0x4200a9;
        FUN_00420ce0(local_8,&local_2c,local_10);
        *in_FS_OFFSET = puStackY_40;
        FUN_0041b434(&local_2c,puStackY_40,puVar5);
        return;
      }
      if (*local_8 != local_12) {
        VariantInit((VARIANTARG *)&local_2c.n2);
        puStackY_40 = (undefined1 *)*in_FS_OFFSET;
        *in_FS_OFFSET = &puStackY_40;
        uStackY_44 = 0x420012;
        FUN_0041bdc0(&local_2c,local_8,local_12);
        uStackY_44 = 0x42001d;
        FUN_0041b874(local_8,&local_2c);
        if (*local_8 != local_12) {
          uStackY_44 = 0x42002e;
          FUN_0041aba8();
        }
        *in_FS_OFFSET = puStackY_40;
        FUN_0041b434(&local_2c,puStackY_40,puVar4);
        return;
      }
      (**(code **)(*local_1c + 0x2c))(local_1c,local_8,local_c);
    }
  }
  else {
    cVar2 = FUN_0042368c(*param_1,&local_18);
    if (cVar2 == '\0') {
      FUN_0041ac98();
    }
    cVar2 = (**(code **)(*local_18 + 8))(local_18,local_c,local_10);
    if (cVar2 == '\0') {
      uVar1 = *local_c;
      if ((uVar1 & 0xfff) < 0x10f) {
        if (uVar1 != *local_8) {
          VariantInit((VARIANTARG *)&local_2c.n2);
          puStackY_40 = (undefined1 *)*in_FS_OFFSET;
          *in_FS_OFFSET = &puStackY_40;
          uStackY_44 = 0x4201c6;
          FUN_0041bdc0(&local_2c,local_8,*local_c);
          uStackY_44 = 0x4201d1;
          FUN_0041b874(local_8,&local_2c);
          if (*local_8 != *local_c) {
            uStackY_44 = 0x4201e4;
            FUN_0041aba8();
          }
          *in_FS_OFFSET = puStackY_40;
          FUN_0041b434(&local_2c,puStackY_40,puVar6);
          return;
        }
        FUN_00420ce0(local_8,local_c,local_10);
      }
      else {
        cVar2 = FUN_0042368c(uVar1,&local_1c);
        if (cVar2 == '\0') {
          FUN_0041ac98();
        }
        else {
          cVar2 = (**(code **)(*local_1c + 4))(local_1c,local_8,local_10);
          if (cVar2 == '\0') {
            FUN_0041ac98();
          }
          else {
            if (*local_8 != local_12) {
              puStackY_40 = (undefined1 *)0x42025a;
              VariantInit((VARIANTARG *)&local_2c.n2);
              puStackY_40 = &LAB_004202a9;
              uStackY_44 = *in_FS_OFFSET;
              *in_FS_OFFSET = &uStackY_44;
              FUN_0041bdc0(&local_2c,local_8,local_12);
              FUN_0041b874(local_8,&local_2c);
              if (*local_8 != local_12) {
                FUN_0041aba8();
              }
              *in_FS_OFFSET = uStackY_44;
              puStackY_40 = (undefined1 *)0x4202a8;
              FUN_0041b434(&local_2c,uStackY_44,puVar3);
              return;
            }
            puStackY_40 = (undefined1 *)0x4202c2;
            (**(code **)(*local_1c + 0x2c))(local_1c,local_8,local_c);
          }
        }
      }
    }
    else {
      if (*local_c != local_14) {
        VariantInit((VARIANTARG *)&local_2c.n2);
        puVar3 = &LAB_0042015f;
        puStackY_40 = (undefined1 *)*in_FS_OFFSET;
        *in_FS_OFFSET = &puStackY_40;
        uStackY_44 = 0x420128;
        FUN_0041bdc0(&local_2c,local_c,local_14);
        if (local_2c.n2.vt != local_14) {
          uStackY_44 = 0x420137;
          FUN_0041aba8();
        }
        uStackY_44 = local_10;
        (**(code **)(*local_18 + 0x2c))(local_18,local_8,&local_2c);
        *in_FS_OFFSET = uStackY_44;
        puStackY_40 = (undefined1 *)0x42015e;
        FUN_0041b434(&local_2c,uStackY_44,puVar3);
        return;
      }
      (**(code **)(*local_18 + 0x2c))(local_18,local_8,local_c);
    }
  }
  return;
}

