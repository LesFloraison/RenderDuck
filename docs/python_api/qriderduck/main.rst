API Reference: qriderduck Main Interfaces
=========================================

This is the API reference for the functions, classes, and enums in the ``qriderduck`` module which represents the UI-specific interface for integrating with the UI and writing UI extensions. For more high-level information and instructions on using the python API, see :doc:`../index` and :doc:`../ui_extensions`.

.. contents:: Sections
   :local:

.. module:: qriderduck

Context
-------

.. autoclass:: qriderduck.CaptureContext
  :members:

Replay Manager
--------------

.. autoclass:: qriderduck.ReplayManager
  :members:

RGP Interop Control
-------------------

.. autoclass:: qriderduck.RGPInterop
  :members:


CaptureViewer Interface
------------------------

.. autoclass:: qriderduck.CaptureViewer
  :members:

Helpers
-------

.. autoclass:: qriderduck.BufferInterpreter
  :members:

.. autoclass:: qriderduck.PackingRules
  :members:

.. autoclass:: qriderduck.ParsedBufferFormat
  :members:

.. autoclass:: qriderduck.ParseError
  :members:

Utilities
---------

.. autoclass:: qriderduck.DockReference
  :members:
  :exclude-members: enum_constants__, 

.. autoclass:: qriderduck.CaptureModifications
  :members:
  :exclude-members: enum_constants__, 

.. autoclass:: qriderduck.CaptureSettings
  :members:

.. autoclass:: qriderduck.EventBookmark
  :members:

