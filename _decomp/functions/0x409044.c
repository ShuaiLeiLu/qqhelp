// rea decompile_all
// name: FUN_00409044
// address: 0x409044
// body: available
// range: 0x409044-0x40915c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte * FUN_00409044(int param_1,byte *param_2)

{
  longlong lVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  
  lVar1 = (ulonglong)(param_1 + 1) * 0x89705f41;
  uVar5 = (uint)((ulonglong)lVar1 >> 0x20);
  uVar4 = uVar5 >> 0x1d;
  uVar6 = (uVar5 & 0x1fffffff) * 5 + ((uint)lVar1 >> 0x1e);
  *param_2 = (byte)((ulonglong)lVar1 >> 0x3d) | 0x30;
  param_2 = param_2 + (uVar4 != 0);
  uVar2 = uVar6 >> 0x1c;
  *param_2 = (byte)(uVar6 >> 0x1c) | 0x30;
  uVar5 = (uVar6 & 0xfffffff) * 5;
  param_2 = param_2 + (uVar4 != 0 || uVar2 != 0);
  uVar3 = uVar5 >> 0x1b;
  uVar7 = (uVar6 & 0xfffffff) * 5 & 0x7ffffff;
  *param_2 = (byte)(uVar5 >> 0x1b) | 0x30;
  uVar5 = uVar7 * 5;
  param_2 = param_2 + ((uVar4 != 0 || uVar2 != 0) || uVar3 != 0);
  uVar6 = uVar5 >> 0x1a;
  uVar8 = uVar7 * 5 & 0x3ffffff;
  *param_2 = (byte)(uVar5 >> 0x1a) | 0x30;
  uVar5 = uVar8 * 5;
  param_2 = param_2 + (((uVar4 != 0 || uVar2 != 0) || uVar3 != 0) || uVar6 != 0);
  uVar7 = uVar5 >> 0x19;
  uVar9 = uVar8 * 5 & 0x1ffffff;
  *param_2 = (byte)(uVar5 >> 0x19) | 0x30;
  uVar5 = uVar9 * 5;
  param_2 = param_2 + ((((uVar4 != 0 || uVar2 != 0) || uVar3 != 0) || uVar6 != 0) || uVar7 != 0);
  uVar8 = uVar5 >> 0x18;
  uVar9 = uVar9 * 5 & 0xffffff;
  *param_2 = (byte)(uVar5 >> 0x18) | 0x30;
  param_2 = param_2 + (((((uVar4 != 0 || uVar2 != 0) || uVar3 != 0) || uVar6 != 0) || uVar7 != 0) ||
                      uVar8 != 0);
  uVar5 = uVar9 * 5 >> 0x17;
  uVar10 = uVar9 * 5 & 0x7fffff;
  *param_2 = (byte)uVar5 | 0x30;
  param_2 = param_2 + ((((((uVar4 != 0 || uVar2 != 0) || uVar3 != 0) || uVar6 != 0) || uVar7 != 0)
                       || uVar8 != 0) || uVar5 != 0);
  uVar9 = uVar10 * 5 >> 0x16;
  uVar11 = uVar10 * 5 & 0x3fffff;
  *param_2 = (byte)uVar9 | 0x30;
  param_2 = param_2 + (((((((uVar4 != 0 || uVar2 != 0) || uVar3 != 0) || uVar6 != 0) || uVar7 != 0)
                        || uVar8 != 0) || uVar5 != 0) || uVar9 != 0);
  uVar10 = uVar11 * 5 >> 0x15;
  *param_2 = (byte)uVar10 | 0x30;
  param_2[(((((((uVar4 != 0 || uVar2 != 0) || uVar3 != 0) || uVar6 != 0) || uVar7 != 0) ||
            uVar8 != 0) || uVar5 != 0) || uVar9 != 0) || uVar10 != 0] =
       (byte)((uVar11 * 5 & 0x1fffff) * 5 >> 0x14) | 0x30;
  return param_2 + ((((((((uVar4 != 0 || uVar2 != 0) || uVar3 != 0) || uVar6 != 0) || uVar7 != 0) ||
                      uVar8 != 0) || uVar5 != 0) || uVar9 != 0) || uVar10 != 0) + 1;
}

